/**
* @file
* @brief This class is used to manage the color of the model.
* The color of the model includes point color and cell color.
* The color comes from the scalar array.
* @version  v1.0.0
* @date     1/6/2024
* @author   xs
* @par Copyright(c): Hangzhou Dianzi University iGame Laboratory
* @par History:
*    v1.0.0: xs, 6/1/2024, first create this file\n
*/
#ifndef iGameModelColorManager_h
#define iGameModelColorManager_h
#include "iGameManager.h"
#include "iGameScalarsToColors.h"

IGAME_NAMESPACE_BEGIN
class  iGameModelColorManager : public iGameObject {
	iGameDefineNewObjectMacro(iGameModelColorManager, iGameObject);
public:
	static iGameModelColorManager* Instance() {
		static iGameModelColorManager ins;
		return &ins;
	}
	~iGameModelColorManager();
	enum ColorType {
		POINT,
		CELL
	};
	void SetScalarData(iGameDataArray*, igIndex);
	void SetCurrentSelectedScalarIdx(igIndex idx);
	void SetCurrentScalarComponentIdx(igIndex idx);
	void InitScalarRange();
	void UpdateDrawInfoWithColor();
	void UpdateColorData();
	void UpdateModelColorWithPointType();
	void UpdateModelColorWithCellType();
	void GenDrawDataWithCellType();
	void SetColorType(ColorType colorType);
	iGameScalarsToColors* GetColorMapper() { return this->ColorMapper; };
	iGameFloatArray* GetColorData();
	igIndex GetCurrentSelectedScalarIndex();
	igIndex GetCurrentScalarComponents();
private:
	iGameModelColorManager();
	ColorType colorType = POINT;
	iGameManager* manager{ nullptr };
	iGameScalarsToColors* ColorMapper;
	iGameDataArray* scalarData{ nullptr };
	igIndex scalarItem;
	iGameFloatArray* colorData{ nullptr };
	iGameDoubleArray* pointsDataWithCellType;
	igIndex pointsNumWithCellType;
	MappingData* renderDataWithCellType;
	igIndex currentSelectedScalarIdx{ -1 };
	igIndex currentScalarComponentIdx{ -1 };
};

IGAME_NAMESPACE_END
#endif //iGameModelColorManager_h