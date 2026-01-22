#ifndef iGamePickItem_h
#define iGamePickItem_h

#include "iGameManager.h"

IGAME_NAMESPACE_BEGIN
class iGamePickItem : public iGameObject {
	iGameDefineNewObjectMacro(iGamePickItem, iGameObject);
public:
	static iGamePickItem* New() { return new iGamePickItem; }
	~iGamePickItem() {};

	void setMesh(iGameMesh* _mesh) { this->mesh = _mesh; };
	void setDataSet(iGameDataSet* _dataset) { this->DataSet = _dataset; };
	void setEpsilon(float e) { this->epsilon = e; };
	igIndex PickPointWithNearstPosition(float x, float y, float z);
	igIndex PickPointWithNearstRay(Point p, Vector3f dir);
	void PickPointWithFrame(std::vector<Vector4f>planes, iGameIntArray* ret);
	float iGamePickItem::point2LineDis(Vector3f point1, Vector3f point2, Vector3f point0);

protected:
	iGamePickItem() {
		auto model = iGameManager::Instance()->GetCurrentModel();
		if (model != nullptr) {
			this->DataSet = model->DataSet;
			this->mesh = model->Mesh;
		}
	};


private:
	iGameMesh* mesh{ nullptr };
	iGameDataSet* DataSet{ nullptr };
	igIndex ret = 0;
	float epsilon = 0.0;
};
IGAME_NAMESPACE_END
#endif