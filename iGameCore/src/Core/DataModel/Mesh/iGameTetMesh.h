#ifndef iGameTetMesh_h
#define iGameTetMesh_h

#include "iGameGenericVolumeMesh.h"

IGAME_NAMESPACE_BEGIN
class iGameTetMesh : public iGameGenericVolumeMesh<iGameTetra, iGameTriangle> {
	typedef iGameGenericVolumeMesh<iGameTetra, iGameTriangle> SuperType;
	iGameDefineNewObjectMacro(iGameTetMesh, SuperType);

public:
	static iGameTetMesh* New() { return new iGameTetMesh; }
	~iGameTetMesh() { }

	void Mapping() override
	{
		if (!this->Faces) {
			this->BuildFaces();
		}
		this->RenderData->SetTriData(this->Faces->GetRawPointer(), this->GetNumberOfFaces());
	}
	void MappingWithCellColor() {
		delete tmpTris;
		tmpTris = iGameIntArray::New();
		int ccnt = this->GetNumberOfVolumes();
		//int ccnt = 10;
		tmpTris->Resize(ccnt * 4 * 3);
		int size = ccnt * 12;
		for (int i = 0; i < size; i++) {
			tmpTris->AddValue(i);
		}
		this->RenderData->SetTriData(tmpTris->GetRawPointer(), ccnt * 4);
	}

	bool IsCollapsableFace(igIndex faceId) {
		return true;
	}

	void CollapseFace(igIndex faceId)
	{
		igIndex f[3];
		this->GetFaceVertIds(faceId, f);	
		
		//igIndex newPoint = this->AddVertex(Point(0, 0, 0));
		std::vector<VectorD<igIndex, 4>> newVolumes;
		for (int i = 0; i < 3; i++) {
			Links link = this->GetVertNeighborVolumes(f[i]);
			for (int j = 0; j < link.Size; j++) {
				igIndex volume[4];
				this->GetVolumeVertIds(link[j], volume);
				int count = 0, v_id;
				for (int m = 0; m < 4; m++) {
					for (int n = 0; n < 3; n++) {
						if (volume[m] == f[n]) {
							count++;
							v_id = m;
							break;
						}
					}
				}
				if (count == 1) {
					volume[v_id] = f[0];
					//newVolumes.push_back(volume);
					newVolumes.push_back(volume);
				}
				this->DeleteVolume(link[j], false);
			}
		}
		
		for (int i = 0; i < newVolumes.size(); i++) {
			this->AddVolume(newVolumes[i].Pointer(), 4);
		}
		//std::vector<igIndex> faces;
		//for (int i = 0; i < 3; i++) {
		//	Links link = this->GetVertNeighborFaces(f[i]);
		//	for (int j = 0; j < link.Size; j++) {
		//		igIndex nei_f[3];
		//		this->GetFaceVertIds(link[j], nei_f);
		//		int count = 0, v_id;
		//		for (int m = 0; m < 3; m++) {
		//			for (int n = 0; n < 3; n++) {
		//				if (f[m] == nei_f[n]) {
		//					count++;
		//					v_id = n;
		//					break;
		//				}
		//			}
		//		}
		//		if (count == 1 && link[j] != faceId) {
		//			faces.push_back(link[j]);
		//			if (i != 0) {
		//				this->Tables[VERT2FACE]->InsertLink(f[0], link[j]);
		//				auto tri = this->GetFace(link[j]);
		//				tri.v(v_id) = f[0];
		//			}
		//		}
		//		else {
		//			this->DeleteFace(link[j]);
		//		}
		//	}
		//}

		//std::set<igIndex> st;
		//for (int i = 0; i < 3; i++) {
		//	Links link = this->GetVertNeighborFaces(f[i]);
		//	for (int j = 0; j < link.Size; j++) {
		//		st.insert(link[j]);
		//	}
		//}

		//for (auto it : st) {
		//	igIndex nei_f[3];
		//	this->GetFaceVertIds(it, nei_f);
		//	int count = 0;
		//	for (int i = 0; i < 3; i++) {
		//		for (int j = 0; j < 3; j++) {
		//			if (f[i] == nei_f[j]) {
		//				count++;
		//				break;
		//			}
		//		}
		//	}
		//	if (count == 1) {
		//		auto tri = this->GetFace(it);
		//		int i = 0;
		//		for (int flag = 1; i < 3 && flag; i++) {
		//			for (int j = 0; j < 3; j++) {
		//				if (tri.v(i) == f[j]) {
		//					tri.v(i) = f[0];
		//					flag = 0;
		//					break;
		//				}
		//			}
		//		}
		//		if (i != 0) {
		//			this->Tables[VERT2FACE]->InsertLink(f[0], it);
		//		}
		//	}
		//	else {
		//		this->DeleteFace(it);
		//	}
		//}
		//this->DeleteFace(faceId);
		//this->DelMask[VERT]->MarkDeleted(f[1]);
		//this->DelMask[VERT]->MarkDeleted(f[2]);
	}

protected:
	iGameTetMesh() { }

};
IGAME_NAMESPACE_END
#endif