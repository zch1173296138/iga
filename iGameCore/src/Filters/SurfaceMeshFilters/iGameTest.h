#ifndef iGameTest_h
#define iGameTest_h

#include "iGameMeshAlgorithm.h"
#include "iGameTetMesh.h"
#include "iGameTriMesh.h"
#include "iGameOctree.h"

IGAME_NAMESPACE_BEGIN
class iGameTest : public iGameMeshAlgorithm {
    iGameDefineNewObjectMacro(iGameTest, iGameMeshAlgorithm);
public:
    static iGameTest* New() { return new iGameTest; }
    ~iGameTest() {};

	const char* GetAlgorithmName() override {
		return "Test";
	}

protected:
	iGameTest() { };
	iGameTriMesh* Mesh{ nullptr };

    bool RequestData(iGameInformationMap* inInfo, iGameInformationMap* outInfo) override {
		// 输入数据从 inInfo 中获取，输出数据放到 outInfo
		if (!inInfo)
		{
			return false;
		}

		this->Mesh = iGameTriMesh::SafeDownCast(inInfo->GetObject(MESH_KEY()));

		// 更新进度，会自动反应到界面
		this->UpdateProgress(0.01);

		if (this->Mesh == nullptr)
		{
			return false;
		}

		// 如果还是同一个Mesh
		outInfo->Add(MESH_KEY(), this->Mesh);

		//this->Mesh->RequestCellStatus();

		//igIndex faceId = 1000;
		//igIndex f[3];
		//std::set<igIndex> st;
		//this->Mesh->GetFaceVertIds(faceId, f);
		//std::vector<igIndex> faces;
		//for (int i = 0; i < 3; i++) {
		//	Links link = this->Mesh->GetVertNeighborFaces(f[i]);
		//	for (int j = 0; j < link.Size; j++) {
		//		igIndex nei_f[3];
		//		this->Mesh->GetFaceVertIds(link[j], nei_f);
		//		int count = 0;
		//		for (int m = 0; m < 3; m++) {
		//			for (int n = 0; n < 3; n++) {
		//				if (f[m] == nei_f[n]) {
		//					count++;
		//					break;
		//				}
		//			}
		//		}
		//		if (count == 1 && link[j] != faceId) {
		//			faces.push_back(link[j]);
		//			st.insert(link[j]);
		//		}
		//	}
		//}


		//this->Mesh->CollapseFace(faceId);
		//Links link = this->Mesh->GetVertNeighborFaces(f[0]);
		//for (int i = 0; i < link.Size; i++) {
		//	st.insert(link[i]);
		//}
		//this->Mesh->GarbageCollection();

	
		return true;
    }

};
IGAME_NAMESPACE_END
#endif