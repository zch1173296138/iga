#include "iGameColorMap.h"
IGAME_NAMESPACE_BEGIN

iGameColorMap::iGameColorMap() {
	this->ColorBar = iGameFloatArray::New();
	this->ColorRange = iGameFloatArray::New();
	InitColorBarByFourSegmentType();
}
iGameColorMap::~iGameColorMap() {

}
void iGameColorMap::InitColorBarByOneSegmentType()
{
	delete ColorBar;
	ColorBar = iGameFloatArray::New();
	ColorBar->SetNumberOfComponents(3);
	ColorBar->Resize(2);
	ColorBar->AddTuple3(0.0, 0.0, 0.0);
	ColorBar->AddTuple3(1.0, 1.0, 1.0);
	delete ColorRange;
	ColorRange = iGameFloatArray::New();
	ColorRange->Resize(2);
	ColorRange->AddValue(0.0);
	ColorRange->AddValue(1.0);
	ColorBarSize = 1;
}
void iGameColorMap::InitColorBarByTwoSegmentType()
{
	delete ColorBar;
	ColorBar = iGameFloatArray::New();
	ColorBar->SetNumberOfComponents(3);
	ColorBar->Resize(3);
	ColorBar->AddTuple3(0.0, 0.0, 1.0);
	ColorBar->AddTuple3(1.0, 1.0, 1.0);
	ColorBar->AddTuple3(1.0, 0.0, 0.0);
	delete ColorRange;
	ColorRange = iGameFloatArray::New();
	ColorRange->Resize(3);
	ColorRange->AddValue(0.0);
	ColorRange->AddValue(0.5);
	ColorRange->AddValue(1.0);
	ColorBarSize = 2;
}
void iGameColorMap::InitColorBarByFourSegmentType()
{
	delete ColorBar;
	ColorBar = iGameFloatArray::New();
	ColorBar->SetNumberOfComponents(3);
	ColorBar->Resize(5);
	ColorBar->AddTuple3(0.0, 0.0, 1.0);
	ColorBar->AddTuple3(0.0, 1.0, 1.0);
	ColorBar->AddTuple3(0.0, 1.0, 0.0);
	ColorBar->AddTuple3(1.0, 1.0, 0.0);
	ColorBar->AddTuple3(1.0, 0.0, 0.0);
	delete ColorRange;
	ColorRange = iGameFloatArray::New();
	ColorRange->Resize(5);
	ColorRange->AddValue(0.0);
	ColorRange->AddValue(0.25);
	ColorRange->AddValue(0.5);
	ColorRange->AddValue(0.75);
	ColorRange->AddValue(1.0);
	ColorBarSize = 4;
}
void iGameColorMap::InitColorBarByFiveSegmentType()
{
	delete ColorBar;
	ColorBar = iGameFloatArray::New();
	ColorBar->SetNumberOfComponents(3);
	ColorBar->Resize(6);
	ColorBar->AddTuple3(0.0, 0.0, 1.0);
	ColorBar->AddTuple3(0.0, 1.0, 1.0);
	ColorBar->AddTuple3(0.0, 1.0, 0.0);
	ColorBar->AddTuple3(1.0, 1.0, 0.0);
	ColorBar->AddTuple3(1.0, 0.0, 0.0);
	ColorBar->AddTuple3(1.0, 0.0, 1.0);
	delete ColorRange;
	ColorRange = iGameFloatArray::New();
	ColorRange->Resize(6);
	ColorRange->AddValue(0.0);
	ColorRange->AddValue(0.2);
	ColorRange->AddValue(0.4);
	ColorRange->AddValue(0.6);
	ColorRange->AddValue(0.8);
	ColorRange->AddValue(1.0);
	ColorBarSize = 5;
}
void iGameColorMap::SetColorBar(int index, float r, float g, float b)
{
	float rgb[3]{ r,g,b };
	ColorBar->SetTuple(index, rgb);
}
void  iGameColorMap::SetColorRange(int index, float& x) {
	this->ColorRange->SetValue(index, x);
}

void iGameColorMap::DeleteIndexColor(int index)
{
	iGameFloatArray* retColor = iGameFloatArray::New();
	iGameFloatArray* retRange = iGameFloatArray::New();
	retColor->SetNumberOfComponents(3);
	float color[3];
	for (int i = 0; i <= ColorBarSize; i++) {
		if (i == index)continue;
		this->ColorBar->GetTuple(i, color);
		retColor->AddTuple(color);
		retRange->AddValue(ColorRange->GetValue(i));
	}
	delete ColorBar;
	delete ColorRange;
	ColorBar = retColor;
	ColorRange = retRange;
	ColorBarSize--;
}
void iGameColorMap::AddColorBar(int index, float r, float g, float b)
{
	iGameFloatArray* ret = iGameFloatArray::New();
	ret->SetNumberOfComponents(3);
	for (int i = 0; i < index; i++) {
		float color[3];
		ColorBar->GetTuple(i, color);
		ret->AddTuple(color);
	}
	ret->AddTuple3(r, g, b);
	for (int i = index; i <= ColorBarSize; i++) {
		float color[3];
		ColorBar->GetTuple(i, color);
		ret->AddTuple(color);
	}
	ColorBarSize = std::min(ret->GetNumberOfTuples() - 1, this->ColorRange->GetNumberOfTuples() - 1);
	delete ColorBar;
	ColorBar = ret;
}
void iGameColorMap::AddColorRange(int index, float x)
{
	iGameFloatArray* ret = iGameFloatArray::New();
	for (int i = 0; i < index; i++) {
		ret->AddValue(ColorRange->GetValue(i));
	}
	ret->AddValue(x);
	for (int i = index; i <= ColorBarSize; i++) {
		ret->AddValue(ColorRange->GetValue(i));
	}
	ColorBarSize = std::min(ret->GetNumberOfTuples() - 1, this->ColorBar->GetNumberOfTuples() - 1);
	delete ColorRange;
	ColorRange = ret;
}

void iGameColorMap::MapColor(float value, float rgb[3])
{
	int idx = 0;
	float st_v, fi_v, local_v;
	for (idx = 0; idx <= ColorBarSize; idx++) {
		if (value < ColorRange->GetValue(idx)) {
			break;
		}
	}

	float startRGB[3];
	float finalRGB[3];
	//std::cout << idx << std::endl;
	if (idx == 0) {
		ColorBar->GetTuple(idx, startRGB);
		st_v = 0.0;
	}
	else {
		ColorBar->GetTuple(idx - 1, startRGB);
		st_v = ColorRange->GetValue(idx - 1);

	}
	if (idx == ColorBarSize + 1) {
		ColorBar->GetTuple(ColorBarSize, finalRGB);
		fi_v = 1.0;
	}
	else {
		ColorBar->GetTuple(idx, finalRGB);
		fi_v = ColorRange->GetValue(idx);
	}
	local_v = (value - st_v) / (fi_v - st_v);

	//std::cout << st_v << " " << fi_v << " " << local_v << std::endl;
	//std::cout << startRGB[0] << " " << startRGB[1] << " " << startRGB[2] << "\n";
	//std::cout << finalRGB[0] << " " << finalRGB[1] << " " << finalRGB[2] << "\n";
	rgb[0] = local_v * finalRGB[0] + (1 - local_v) * startRGB[0];
	rgb[1] = local_v * finalRGB[1] + (1 - local_v) * startRGB[1];
	rgb[2] = local_v * finalRGB[2] + (1 - local_v) * startRGB[2];
	//std::cout << rgb[0] << " " << rgb[1] << " " << rgb[2] << "\n";
}
iGameFloatArray* iGameColorMap::GetColorBarDrawInfo()
{
	iGameFloatArray* ret = iGameFloatArray::New();
	ret->SetNumberOfComponents(3);
	float color[16];
	for (int i = 0; i < ColorBarSize; i++) {
		ColorBar->GetTuple(i, color);
		ret->AddTuple3(-0.95f, ColorRange->GetValue(i) - 0.9, 0.0);
		ret->AddTuple3(color[0], color[1], color[2]);
		ret->AddTuple3(-0.90f, ColorRange->GetValue(i) - 0.9, 0.0);
		ret->AddTuple3(color[0], color[1], color[2]);

		ColorBar->GetTuple(i + 1, color);
		ret->AddTuple3(-0.90, ColorRange->GetValue(i + 1) - 0.9, 0.0);
		ret->AddTuple3(color[0], color[1], color[2]);
		ret->AddTuple3(-0.95, ColorRange->GetValue(i + 1) - 0.9, 0.0);
		ret->AddTuple3(color[0], color[1], color[2]);
	}
	return ret;
}

IGAME_NAMESPACE_END
