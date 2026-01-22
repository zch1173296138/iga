#pragma once
#include "iGameMeshAlgorithm.h"
#include "iGamePolyMesh.h"
#include "qdm_tools.h"
#include "run_instant_mesh_field.h"
#include "iGameDataArrayTemplate.h" // 引入以支持 PointData 读取

IGAME_NAMESPACE_BEGIN
    class QuadDominant : public iGameMeshAlgorithm {
    iGameDefineNewObjectMacro(QuadDominant, iGameMeshAlgorithm);
    public:
        static QuadDominant* New() { return new QuadDominant; }
        ~QuadDominant() {};

        const char* GetAlgorithmName() override {
            return "QuadDominantRemeshing";
        }

    protected:
        QuadDominant() { };
        iGamePolyMesh* Mesh{ nullptr };

        bool RequestData(iGameInformationMap* inInfo, iGameInformationMap* outInfo) override {
            if (!inInfo) return false;

            iGameTriMesh* mesh = iGameTriMesh::SafeDownCast(inInfo->GetObject(MESH_KEY()));
            if (mesh == nullptr) return false;

            // ========================= 获取参数 =========================
            int qd_mode = inInfo->GetInt("qd_mode");
            int tri_layer = inInfo->GetInt("tri_layer");
            double re_scale = inInfo->GetDouble("re_scale"); // 尺寸数值
            bool re_do_ang = inInfo->GetBool("re_do_ang");
            bool re_keep_feature = inInfo->GetBool("re_keep_feature");
            double crease_angle = inInfo->GetDouble("crease_angle");

            int size_mode = inInfo->GetInt("size_mode");
            // 新增参数：固定尺寸模式下的子模式 (0: 绝对尺寸, 1: 相对尺寸)
            int fixed_scale_mode = inInfo->GetInt("fixed_scale_mode");

            double sf_inner_cons_th = inInfo->GetDouble("sf_inner_cons_th");
            double avl_sizeK = inInfo->GetDouble("avl_sizeK");
            int smooth_iter = inInfo->GetInt("smooth_iter");
            double smooth_step = inInfo->GetDouble("smooth_step");
            double max_angle = inInfo->GetDouble("max_angle") * PI / 180;
            double min_angle = inInfo->GetDouble("min_angle") * PI / 180;
            double para_collision = inInfo->GetDouble("para_collision");
            double para_axis = inInfo->GetDouble("para_axis");
            double para_point = inInfo->GetDouble("para_point");
            double para_edge = inInfo->GetDouble("para_edge");
            double para_innerTri = inInfo->GetDouble("para_innerTri");

            double avl_size = 0;

            if (qd_mode == 1) {
                if (tri_layer < 0) tri_layer = 0;
                re_scale = -1;
            }

            this->UpdateProgress(0.01);

            // 构建拓扑
            mesh->RequestCellStatus();
            if (mesh->EdgeNotBuild())      mesh->BuildEdges();
            if (mesh->Vert2EdgeNotBuild()) mesh->BuildVertToEdgeLink();
            if (mesh->Vert2FaceNotBuild()) mesh->BuildVertToFaceLink();
            if (mesh->Edge2FaceNotBuild()) mesh->BuildEdgeToFaceLink();
            if (mesh->Face2FaceNotBuild()) mesh->BuildFaceToFaceLink();
            mesh->InitFaceDomain();

            this->UpdateProgress(0.1);
            this->ResetProgressShiftScale();

            std::cout << "resizing...\n";
            clock_t time1 = clock();

            // ========================= 自动缩放因子检测 =========================
            // 无论何种模式，先检测模型是否被 STLReader 自动放大了
            double autoScaleFactor = 1.0;
            if (mesh->GetPointData()) {
                iGameDataArray* scaleArr = mesh->GetPointData()->GetScalars("IGAME_SCALE_FACTOR");
                if (scaleArr && scaleArr->GetNumberOfValues() > 0) {
                    iGameFloatArray* fArr = dynamic_cast<iGameFloatArray*>(scaleArr);
                    if (fArr) {
                        autoScaleFactor = fArr->GetValue(0);
                    } else {
                        iGameDataArrayTemplate<double>* dArr = dynamic_cast<iGameDataArrayTemplate<double>*>(scaleArr);
                        if (dArr) autoScaleFactor = dArr->GetValue(0);
                    }
                    std::cout << "[QuadDominant] Detected Auto-Scale Factor: " << autoScaleFactor << std::endl;
                }
            }
            // ===================================================================

            std::function<double(iGame::Vector3d, iGame::Vector3d)> angle_vectors =
                    [=](iGame::Vector3d v1, iGame::Vector3d v2) {
                        double a = v1 * v2 / (v1.Norm() * v2.Norm());
                        if (a < -1)a = -1; if (a > 1)a = 1; return acos(a);
                    };

            int nk = 0;
            double avl = 0; // 特征线总长度
            if (mesh->DomainSize() < 2) re_do_ang = true;

            // 特征线检测与 avl 计算
            mesh->meshBeids.clear();
            mesh->meshBvids.clear();
            if (re_do_ang && crease_angle >= 0) {
                double sizeAng = crease_angle * PI / 180;
                for (igIndex eid = 0; eid < mesh->GetNumberOfEdges(); eid++) {
                    if (!mesh->IsValidEdge(eid)) continue;
                    std::vector<igIndex> evhs(2); mesh->GetEdgeVertIds(eid, evhs.data());
                    auto nfhs = mesh->GetEdgeNeighborFaces(eid);
                    if (nfhs.Size != 2) {
                        mesh->meshBeids.insert(eid); mesh->meshBvids.insert(evhs[0]); mesh->meshBvids.insert(evhs[1]);
                        avl += (mesh->GetPoint(evhs[0]) - mesh->GetPoint(evhs[1])).Norm(); nk++; continue;
                    }
                    std::vector<igIndex> vhs; vhs.push_back(evhs[0]); vhs.push_back(evhs[1]);
                    for (int i = 0; i < nfhs.Size; i++) {
                        std::vector<igIndex> _vhs(3); mesh->GetFaceVertIds(nfhs[i], _vhs.data());
                        for (auto vh : _vhs) if (vh != vhs[0] && vh != vhs[1]) { vhs.push_back(vh); break; }
                    }
                    iGame::Vector3d v0 = mesh->GetPoint(vhs[1]) - mesh->GetPoint(vhs[0]);
                    iGame::Vector3d n1 = v0.Cross(mesh->GetPoint(vhs[2]) - mesh->GetPoint(vhs[0]));
                    iGame::Vector3d n2 = (mesh->GetPoint(vhs[3]) - mesh->GetPoint(vhs[0])).Cross(v0);
                    if ((n1 * n2) / (n1.Norm() * n2.Norm()) <= cos(sizeAng)) {
                        mesh->meshBeids.insert(eid); mesh->meshBvids.insert(evhs[0]); mesh->meshBvids.insert(evhs[1]);
                        avl += (mesh->GetPoint(evhs[0]) - mesh->GetPoint(evhs[1])).Norm(); nk++;
                    }
                }
            }
            if (re_keep_feature) {
                for (igIndex eid = 0; eid < mesh->GetNumberOfEdges(); eid++) {
                    if (!mesh->IsValidEdge(eid) || mesh->meshBeids.count(eid)) continue;
                    std::vector<igIndex> evhs(2); mesh->GetEdgeVertIds(eid, evhs.data());
                    auto nfhs = mesh->GetEdgeNeighborFaces(eid);
                    if (nfhs.Size != 2 || mesh->faceD(nfhs[0]) != mesh->faceD(nfhs[1])) {
                        mesh->meshBeids.insert(eid); mesh->meshBvids.insert(evhs[0]); mesh->meshBvids.insert(evhs[1]);
                        avl += (mesh->GetPoint(evhs[0]) - mesh->GetPoint(evhs[1])).Norm(); nk++;
                    }
                }
            }

            // ========================= 尺寸逻辑核心修改 =========================
            if (size_mode != 2 || re_scale <= 0) {
                if (re_scale <= 0 && size_mode == 2) std::cout << "Resize : Invalid scale <= 0.\n";
                if (nk == 0 && size_mode == 2) std::cout << "Warn : no feature lines found for boundary constraint!\n";
            }
            else {
                // 固定尺寸模式 (size_mode == 2)

                if (fixed_scale_mode == 1) {
                    // Mode 1: 相对尺寸 (Relative)
                    // avl_size = 平均边长 * re_scale
                    // 注意：这里不需要乘 autoScaleFactor，因为 avl 已经是放大后的模型的边长了

                    if (nk > 0) {
                        avl /= nk; // 计算特征线的平均长度
                        avl_size = avl * re_scale;
                        std::cout << "Target Size (Relative to Feature): " << avl_size << " (AvgL: " << avl << " * Scale: " << re_scale << ")\n";
                    } else {
                        // 如果没有特征线，退化为使用全网格平均边长
                        double totalLen = 0;
                        int ecnt = 0;
                        for (igIndex eid = 0; eid < mesh->GetNumberOfEdges(); eid++) {
                            if (mesh->IsValidEdge(eid)) {
                                totalLen += mesh->GetEdgeLength(eid);
                                ecnt++;
                            }
                        }
                        if (ecnt > 0) {
                            avl_size = (totalLen / ecnt) * re_scale;
                            std::cout << "Target Size (Relative to Global): " << avl_size << "\n";
                        } else {
                            // 极端情况：没有边
                            avl_size = re_scale;
                            std::cout << "Target Size (Fallback): " << avl_size << "\n";
                        }
                    }
                } else {
                    // Mode 0: 绝对尺寸 (Absolute)
                    // avl_size = 输入值 * 自动缩放因子
                    // 如果模型被放大了 1000 倍，用户输入的原始尺寸也必须放大 1000 倍才能匹配

                    avl_size = re_scale * autoScaleFactor;
                    std::cout << "Target Size (Absolute): " << avl_size << " (Input: " << re_scale << " * Factor: " << autoScaleFactor << ")\n";
                }

                // ... (后续边界量化逻辑保持不变) ...
                std::unordered_set<igIndex> corner_vhs;
                for (igIndex vid = 0; vid < mesh->GetNumberOfPoints(); vid++) {
                    if (!mesh->IsValidVert(vid) || !mesh->IsOnBoundaryVert(vid)) continue;
                    int m = 0; auto nehs = mesh->GetVertNeighborEdges(vid);
                    for (int i = 0; i < nehs.Size; i++) if (mesh->meshBeids.count(nehs[i])) m++;
                    if (m == 0) continue;
                    if (m != 2) corner_vhs.insert(vid);
                    else {
                        std::vector<iGame::Vector3d> vs;
                        for (int i = 0; i < nehs.Size; i++)
                            if (mesh->IsOnBoundaryEdge(nehs[i]))
                                vs.push_back(mesh->GetPoint(mesh->GetVertFromEdge(vid, nehs[i])) - mesh->GetPoint(vid));
                        if (angle_vectors(vs[0], vs[1]) < 3.0 * PI / 4) corner_vhs.insert(vid);
                    }
                }
                std::unordered_set<igIndex> sdvhs;
                while (true) {
                    bool isok = true; igIndex vh0, pvh; igIndex peh;
                    for (auto vh : mesh->meshBvids) {
                        if (sdvhs.count(vh) || corner_vhs.count(vh)) continue;
                        vh0 = vh; pvh = vh0; auto nehs = mesh->GetVertNeighborEdges(pvh);
                        for (int i = 0; i < nehs.Size; i++) {
                            if (!mesh->IsOnBoundaryEdge(nehs[i])) continue; peh = nehs[i]; break;
                        }
                        sdvhs.insert(vh); isok = false; break;
                    }
                    if (isok) break;
                    while (true) {
                        pvh = mesh->GetVertFromEdge(pvh, peh); if (pvh == vh0 || pvh < 0) break;
                        if (corner_vhs.count(pvh) || sdvhs.count(pvh)) { isok = true; break; }
                        sdvhs.insert(pvh); bool fg = true; auto nehs = mesh->GetVertNeighborEdges(pvh);
                        for (int i = 0; i < nehs.Size; i++) {
                            if (mesh->IsOnBoundaryEdge(nehs[i]) && nehs[i] != peh) { peh = nehs[i]; fg = false; break; }
                        }
                        if (fg) break;
                    }
                    if (!isok) corner_vhs.insert(vh0);
                }

                std::unordered_set<igIndex> seleted_ehs;
                std::vector<std::vector<igIndex>> sevhs;
                for (auto cvh : corner_vhs) {
                    std::vector<igIndex> ehs; auto nehs = mesh->GetVertNeighborEdges(cvh);
                    for (int i = 0; i < nehs.Size; i++) {
                        if (seleted_ehs.find(nehs[i]) != seleted_ehs.end()) continue;
                        if (mesh->meshBeids.count(nehs[i])) ehs.push_back(nehs[i]);
                    }
                    if (ehs.empty()) continue;
                    for (auto peh : ehs) {
                        if (seleted_ehs.find(peh) != seleted_ehs.end()) continue;
                        igIndex eh = peh; std::vector<igIndex> evhs; igIndex pvh = mesh->GetVertFromEdge(cvh, eh);
                        evhs.push_back(cvh); evhs.push_back(pvh); seleted_ehs.insert(eh);
                        while (true) {
                            if (corner_vhs.find(pvh) != corner_vhs.end()) break;
                            eh = -1; auto nehs = mesh->GetVertNeighborEdges(pvh);
                            for (int i = 0; i < nehs.Size; i++) {
                                if (seleted_ehs.count(nehs[i]) == 0 && mesh->meshBeids.count(nehs[i]) != 0) { eh = nehs[i]; break; }
                            }
                            if (eh < 0) break;
                            pvh = mesh->GetVertFromEdge(pvh, eh); evhs.push_back(pvh); seleted_ehs.insert(eh);
                        }
                        sevhs.push_back(evhs);
                    }
                }

                int K, pid, ti; double d, ed, sumL; iGame::Point v1, v2, pv; igIndex peh, pvh, qvh; std::vector<igIndex> tvhs;
                for (int i = 0; i < sevhs.size(); i++) {
                    tvhs = sevhs[i]; sevhs[i].resize(0); sumL = 0.0;
                    for (int j = 0; j < tvhs.size() - 1; j++) sumL += (mesh->GetPoint(tvhs[j]) - mesh->GetPoint(tvhs[j + 1])).Norm();
                    K = int(sumL / avl_size); if (K < 1) K = 1; if (K % 2 != 0) K++;
                    ed = sumL / K; ti = 0; sevhs[i].push_back(tvhs[0]);
                    for (int j = 0; j < K - 1; j++) {
                        d = 0;
                        while (ti < tvhs.size() - 1) {
                            v1 = mesh->GetPoint(tvhs[ti]); v2 = mesh->GetPoint(tvhs[ti + 1]);
                            if (abs(d + (v1 - v2).Norm() - ed) < ed * 0.01) { sevhs[i].push_back(tvhs[ti + 1]); ti++; break; }
                            else if (d + (v1 - v2).Norm() > ed) {
                                pv = v1 + (v2 - v1).Normalized() * (ed - d); pvh = mesh->AddVertex(pv); sevhs[i].push_back(pvh);
                                peh = mesh->GetEdgeId(tvhs[ti], tvhs[ti + 1]); auto nfhs = mesh->GetEdgeNeighborFaces(peh);
                                std::vector<std::vector<igIndex>> nf_vhs; std::vector<int> nf_pids;
                                for (int k = 0; k < nfhs.Size; k++) {
                                    std::vector<igIndex> _vhs(3); mesh->GetFaceVertIds(nfhs[k], _vhs.data());
                                    for (auto p : _vhs) if (p != tvhs[ti] && p != tvhs[ti + 1]) { qvh = p; break; }
                                    int flag = -1;
                                    for (int i = 0; i < 3; i++) if (_vhs[i] == tvhs[ti] && _vhs[(i + 1) % 3] == tvhs[ti + 1]) { flag = 1; break; }
                                    if (flag == 1) { nf_vhs.push_back({ qvh,tvhs[ti],pvh }); nf_vhs.push_back({ qvh,pvh,tvhs[ti + 1] }); }
                                    else { nf_vhs.push_back({ qvh,tvhs[ti+1],pvh }); nf_vhs.push_back({ qvh,pvh,tvhs[ti] }); }
                                    pid = mesh->faceD(nfhs[k]); nf_pids.push_back(pid); nf_pids.push_back(pid);
                                }
                                mesh->DeleteEdge(peh, false);
                                for (int k = 0; k < nf_vhs.size(); k++) { igIndex _fh = mesh->AddFace(nf_vhs[k].data(), nf_vhs[k].size()); mesh->setFaceD(_fh, nf_pids[k]); }
                                mesh->meshBeids.erase(peh); mesh->meshBeids.insert(mesh->GetEdgeId(tvhs[ti], pvh)); mesh->meshBeids.insert(mesh->GetEdgeId(pvh, tvhs[ti + 1]));
                                tvhs[ti] = pvh; break;
                            }
                            d += (v1 - v2).Norm(); ti++;
                        }
                    }
                    sevhs[i].push_back(tvhs.back());
                }
                mesh->meshBvids.clear();
                for (int i = 0; i < sevhs.size(); i++) for (int j = 0; j < sevhs[i].size(); j++) mesh->meshBvids.insert(sevhs[i][j]);
            }
            // ====================================================================

            clock_t time2 = clock();
            std::cout << "resizing done. Time cost: " << time2 - time1 << "ms.\n";

            this->UpdateProgress(0.2);

            std::cout << "computing crossfield by instant-meshes...\n";
            time1 = clock();

            std::vector<std::vector<int>> faces;
            std::vector<Eigen::Vector3d> vertexs;
            std::unordered_map<igIndex, int> vh2idx;
            std::vector<std::pair<int, int>> boundary_vids;
            for (igIndex fid = 0; fid < mesh->GetNumberOfFaces(); fid++) {
                if (!mesh->IsValidFace(fid)) continue;
                std::vector<int> vex; igIndex vids[3]; mesh->GetFaceVertIds(fid, vids);
                if (vids == nullptr) continue;
                for (int i = 0; i < 3; i++) {
                    if (!vh2idx.count(vids[i])) { vh2idx[vids[i]] = vertexs.size(); iGame::Point v = mesh->GetPoint(vids[i]); vertexs.push_back({ v[0],v[1],v[2] }); }
                    vex.push_back(vh2idx[vids[i]]);
                }
                faces.push_back(vex);
            }
            for (igIndex eid = 0; eid < mesh->GetNumberOfEdges(); eid++) {
                if (mesh->IsValidEdge(eid) && mesh->IsOnBoundaryEdge(eid)) {
                    igIndex vids[2]; mesh->GetEdgeVertIds(eid, vids); boundary_vids.push_back({ vh2idx[vids[0]],vh2idx[vids[1]] });
                }
            }

            std::vector<Eigen::Vector3d> normals; std::vector<Eigen::Vector3d> fdirs;

            run_instant_meshes(faces, vertexs, normals, fdirs, crease_angle, boundary_vids);

            std::unordered_map<igIndex, std::vector<iGame::Vector3d>> crossfields;
            for (igIndex vid = 0; vid < mesh->GetNumberOfPoints(); vid++) {
                if (!mesh->IsValidVert(vid)) continue;
                int id = vh2idx[vid]; std::vector<iGame::Vector3d> fds(4); fds[0] = { fdirs[id].x(),fdirs[id].y() ,fdirs[id].z() };
                if (fds[0].Norm() < 1e-8) {
                    auto nvhs = mesh->GetVertNeighborVerts(vid);
                    for (int i = 0; i < nvhs.Size; i++) { auto fd = fdirs[vh2idx[nvhs[i]]]; if (fd.norm() > 1e-8) { fds[0] = { fd.x(),fd.y(),fd.z() }; break; } }
                }
                fds[0].Normalize(); iGame::Vector3d nv = { normals[id].x(),normals[id].y(),normals[id].z() };
                for (int k = 1; k < 4; k++) fds[k] = (nv.Cross(fds[k - 1])).Normalized();
                crossfields[vid] = fds; mesh->SetVertexNormal(vid, nv);
            }

            time2 = clock();
            std::cout << "instant-meshs-field done. Time cost: " << time2 - time1 << "ms.\n";

            this->UpdateProgress(0.3);

            std::cout << "computeSizingFields...\n";
            time1 = clock();

            QDT* qdt = new QDT(); qdt->loadMesh(mesh); qdt->v_crossfields = crossfields; qdt->buildTMesh();

            if (avl_size <= 0) {
                avl_size = 0; int ecnt = 0;
                for (igIndex eid = 0; eid < mesh->GetNumberOfEdges(); eid++) {
                    if (!mesh->IsValidEdge(eid)) continue;
                    avl_size += mesh->GetEdgeLength(eid);
                    ecnt++;
                }
                if (avl_size == 0 || ecnt == 0) return false;
                avl_size = avl_sizeK * avl_size / ecnt;
            }

            if (size_mode == 0) qdt->computeSizingFields(sf_inner_cons_th, avl_size);
            else if (size_mode == 1) qdt->computeSizingFieldsAni(sf_inner_cons_th, avl_size);
            else qdt->computeSizingFieldsConstant(avl_size);

            time2 = clock();
            std::cout << "computeSizingFields done. Time cost: " << time2 - time1 << "ms.\n";

            this->UpdateProgress(0.4);

            time1 = clock();
            std::cout << "running QuadDominantGenerator";

            bool asy_ani = size_mode == 1 ? true : false;
            if (qd_mode == 0) {
                std::cout << "-BIP...\n";
                qdt->genStructuralDominanceMeshBIP(asy_ani, smooth_iter, smooth_step, max_angle, min_angle, para_collision, para_axis, para_point, para_edge, para_innerTri);
            } else {
                std::cout << "-ADF...\n";
                qdt->genStructuralDominanceMeshADF(tri_layer, smooth_iter, smooth_step, max_angle, min_angle, para_axis, para_point, para_edge, para_innerTri);
            }
            outInfo->Add(MESH_KEY(), qdt->getMesh());
            outInfo->Add(DATASET_KEY(), qdt->getDataSet());
            delete qdt;
            time2 = clock();
            std::cout << "QuadDominantGenerator done. Time cost: " << time2 - time1 << "ms.\n";

            this->UpdateProgress(1.0);
            return true;
        }

    };
IGAME_NAMESPACE_END