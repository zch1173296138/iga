#ifndef iGameColorMap_h
#define iGameColorMap_h

#include "iGameDataArrayTemplate.h"

IGAME_NAMESPACE_BEGIN
class iGameDataArray;
class iGameColorMap :public iGameObject {
	iGameDefineNewObjectMacro(iGameColorMap, iGameObject);
public:
	static iGameColorMap* NewInstance() { return new iGameColorMap; }
	~iGameColorMap();

	/*map color to rgb,the value is rescaled to 0.0-1.0*/
	void MapColor(float value, float rgb[3]);
	/*change the color in index position*/
	void SetColorBar(int index, float r, float g, float b);
	void SetColorBar(int index, float rgb[3]) {
		SetColorBar(index, rgb[0], rgb[1], rgb[2]);
	}

	/*change the range in index position*/
	void SetColorRange(int index, float& x);

	/*delete the color in index position*/
	void DeleteIndexColor(int index);

	/*add the color in index position,
	and the colorbar's size will be add when range is added together*/
	void AddColorBar(int index, float r, float g, float b);
	void AddColorBar(int index, float rgb[3]) {
		AddColorBar(index, rgb[0], rgb[1], rgb[2]);
	}
	/*add the range in index position,
      and the colorbar's size will be add when color is added together*/
	void AddColorRange(int index, float x);
	/*init colorbar with default mode,such as white-black,blue-red*/
	void InitColorBarByOneSegmentType();
	void InitColorBarByTwoSegmentType();
	void InitColorBarByFourSegmentType();
	void InitColorBarByFiveSegmentType();

	/*get colorbar*/
	iGameFloatArray* GetColorBar() { return this->ColorBar; };
	/*get color range*/
	iGameFloatArray* GetColorRange() { return this->ColorRange; };
	/*init colorbar with default mode,use size to control*/
	void ResetColorBar(int size) {
		switch (size)
		{
		case 1:
			InitColorBarByOneSegmentType();
			break;

		case 2:
			InitColorBarByTwoSegmentType();
			break;
		case 4:
			InitColorBarByFourSegmentType();
			break;
		case 5:
			InitColorBarByFiveSegmentType();
			break;
		default:
			break;
		}
	}
	/*update full colorbar,will update the data address rather than deeply copy*/
	void UpdateColorMap(iGameFloatArray* colorbar, iGameFloatArray* colorrange) {
		int colorbarsize = colorbar->GetNumberOfTuples();
		int colorrangesize = colorrange->GetNumberOfTuples();
		assert(colorbarsize == colorrangesize);
		assert(colorbar->GetNumberOfComponents() == 3);
		assert(colorrange->GetNumberOfComponents() == 1);
		this->ColorBarSize = colorbarsize - 1;
		UpdateColorBar(colorbar);
		UpdateColorRange(colorrange);
	}
	void UpdateColorBar(iGameFloatArray* colorbar) {
		if (this->ColorBar != nullptr) { delete this->ColorBar; }
		this->ColorBar = colorbar;
	};
	void UpdateColorRange(iGameFloatArray* colorrange) {
		if (this->ColorRange != nullptr) { delete this->ColorRange; }
		this->ColorRange = colorrange;
	};
	// get the colorbar draw info,use to draw colorbar
	iGameFloatArray* GetColorBarDrawInfo();
	/*return the colorbar's size,Note that the number of segments is returned,
	not the size of the array*/
	int GetColorBarSize() { return this->ColorBarSize; }
protected:
	iGameColorMap();
	iGameFloatArray* ColorBar;
	iGameFloatArray* ColorRange;
	int ColorBarSize;
};
IGAME_NAMESPACE_END
#endif