#include "iGameTensorRepresentation.h" 
#include <Eigen/Dense>

using namespace Eigen;
IGAME_NAMESPACE_BEGIN
iGameTensorRepresentation::iGameTensorRepresentation()
{
	this->EllipsoidDrawPoints = iGame::iGameFloatArray::New();
	this->EllipsoidDrawPoints->SetNumberOfComponents(3);
	this->SphereDrawPointsBaseData = iGame::iGamePoints::New();
	this->EllipsoidDrawPointIndexOrders = iGame::iGameIntArray::New();
	this->EllipsoidDrawPointIndexOrders->SetNumberOfComponents(3);
	this->SetSliceNum(5);
	this->scale = 0.01;
}
iGameTensorRepresentation::~iGameTensorRepresentation()
{
	delete EllipsoidDrawPoints;
	delete SphereDrawPointsBaseData;
	delete EllipsoidDrawPointIndexOrders;
}



//------------------------------------------------------------------------------
// Given a 3x3 symmetric tensor, update the widget accordingly.
void iGameTensorRepresentation::SetTensor(double tensor[9])
{
	std::copy(tensor, tensor + 9, this->Tensor);

	this->InitTensorEigenData();
	// Now update the widget/representation from the tensor
	//this->PositionHandles();
	this->UpdateDrawDataFromTensor();
}
void iGameTensorRepresentation::InitTensorEigenData(double tensor[9]) {
	// Evaluate eigenfunctions: set up working matrices
	double m[3][3];
	double v[3][3];

	//Prevent the input matrix from being asymmetric
	for (auto j = 0; j < 3; j++) {
		for (auto i = 0; i < 3; i++) {
			m[i][j] = 0.5 * (tensor[i + 3 * j] + tensor[j + 3 * i]);
		}
	}
	this->InitTensorCharacteristicData(m, this->Eigenvalues, v);
	this->SortTensorCharacteristicData(v);
}
void iGameTensorRepresentation::InitTensorCharacteristicData(double m[3][3], double values[3], double v[3][3]) {


	Matrix3d matrix;
	for (int i = 0; i < 3; ++i) {
		for (int j = 0; j < 3; ++j) {
			matrix(i, j) = m[i][j];
		}
	}

	SelfAdjointEigenSolver<Matrix3d> eigensolver(matrix);
	if (eigensolver.info() != Success) {
		std::cerr << "Eigenvalue computation failed!" << std::endl;
		return;
	}


	for (int i = 0; i < 3; ++i) {
		values[i] = eigensolver.eigenvalues()[i];
	}

	// 将特征向量存储到v数组
	for (int i = 0; i < 3; ++i) {
		for (int j = 0; j < 3; ++j) {
			v[i][j] = eigensolver.eigenvectors()(j, i);
		}
	}
}
void iGameTensorRepresentation::SortTensorCharacteristicData(double vec[3][3])
{
	//Update the tensor information. The tensor data is sorted
  // from largest to smallest eigenvalues.
	double n[3]; // eigenvector norms
	int order[3] = { -1, -1, -1 };
	n[0] = std::abs(this->Eigenvalues[0]);
	n[1] = std::abs(this->Eigenvalues[1]);
	n[2] = std::abs(this->Eigenvalues[2]);
	order[0] = (n[0] >= n[1] ? (n[0] >= n[2] ? 0 : 2) : (n[1] >= n[2] ? 1 : 2)); // max
	order[2] = (n[0] < n[1] ? (n[0] < n[2] ? 0 : 2) : (n[1] < n[2] ? 1 : 2));    // min
	order[1] = 3 - order[0] - order[2];                                          // neat trick ;-)

	this->Eigenvalues[0] = n[order[0]];
	this->Eigenvalues[1] = n[order[1]];
	this->Eigenvalues[2] = n[order[2]];

	std::copy(vec[order[0]], vec[order[0]] + 3, this->Eigenvectors[0]);
	std::copy(vec[order[1]], vec[order[1]] + 3, this->Eigenvectors[1]);
	std::copy(vec[order[2]], vec[order[2]] + 3, this->Eigenvectors[2]);
}

void iGameTensorRepresentation::UpdateDrawDataFromTensor()
{
	//用于tensor可视化，其中glyph放置在TensorPosition处， Eigenvalues和Eigenvectors分别存储特征值和特征向量;
	//float centerPos[3];
	//float dirPos[3];
	//for (int i = 0; i < 3; i++) {
	//	centerPos[i] = (float)this->TensorPosition[i];
	//}
	//for (int i = 0; i < 3; i++) {
	//	EllipsoidDrawPoints->AddTuple(centerPos);
	//	for (int j = 0; j < 3; j++) {
	//		dirPos[j] = centerPos[j] + Eigenvalues[i] * Eigenvectors[i][j];
	//	}
	//	EllipsoidDrawPoints->AddTuple(dirPos);
	//}
	InitEllipsoidDrawPoints();
}
void  iGameTensorRepresentation::GetPointOval(double& rx, double& ry, double& rz, double& a, double& b, iGame::Point& p) {//半径,经度角补角a，纬度角b
	p[0] = rx * sin(a * pi / 180.0) * cos(b * pi / 180.0);
	p[1] = ry * sin(a * pi / 180.0) * sin(b * pi / 180.0);
	p[2] = rz * cos(a * pi / 180.0);
	p = p * this->scale;
	return;
}
void iGameTensorRepresentation::InitEllipsoidDrawPoints(double& rx, double& ry, double& rz, int slices) {
	int i, j, w = 2 * slices, h = slices;
	double a = 0.0, b = 0.0;
	double hStep = 180.0 / (h - 1);
	double wStep = 360.0 / w;
	int length = w * h;
	this->EllipsoidDrawPoints->Reserve(length);
	//EllipsoidPoints.resize(w);
	//for (int i = 0; i < w; i++) {
	//	EllipsoidPoints[i].resize(h);
	//}
	Point tmpP;
	Point radius(rx, ry, rz);
	radius = radius * this->scale;
	Point translation(TensorPosition[0], TensorPosition[1], TensorPosition[2]);
	Point rotate[3];
	rotate[0] = Point(Eigenvectors[0][0], Eigenvectors[1][0], Eigenvectors[2][0]);
	rotate[1] = Point(Eigenvectors[0][1], Eigenvectors[1][1], Eigenvectors[2][1]);
	rotate[2] = Point(Eigenvectors[0][2], Eigenvectors[1][2], Eigenvectors[2][2]);
	Point p;
	for (a = 0.0, i = 0; i < h; i++, a += hStep) {//*************若是用经度角，则从-pi/2开始  均分，直接利用绘制数量做结束条件
		for (b = 0.0, j = 0; j < w; j++, b += wStep) {
			tmpP = this->SphereDrawPointsBaseData->GetPoint(i * w + j).Scale(radius);
			p[0] = tmpP.Dot(rotate[0]);
			p[1] = tmpP.Dot(rotate[1]);
			p[2] = tmpP.Dot(rotate[2]);
			p += translation;
			this->EllipsoidDrawPoints->AddTuple3(p[0], p[1], p[2]);//[i][j]
		}
	}
}
void iGameTensorRepresentation::SetSliceNum(int s) {
	this->slices = s;
	UpdateEllipsoidDrawPointBasedData();
	UpdateEllipsoidDrawPointIndexOrders();
}
void iGameTensorRepresentation::UpdateEllipsoidDrawPointBasedData()
{
	int i, j, w = 2 * slices, h = slices;
	double a = 0.0, b = 0.0;
	double hStep = 180.0 / (h - 1);
	double wStep = 360.0 / w;
	int length = w * h;
	this->SphereDrawPointsBaseData->Reserve(length);
	double degreeScale = pi / 180.0;
	Point p;
	for (a = 0.0, i = 0; i < h; i++, a += hStep) {
		for (b = 0.0, j = 0; j < w; j++, b += wStep) {
			p[0] = sin(a * degreeScale) * cos(b * degreeScale);
			p[1] = sin(a * degreeScale) * sin(b * degreeScale);
			p[2] = cos(a * pi / 180.0);
			this->SphereDrawPointsBaseData->AddPoint(p);
		}
	}
}

void iGameTensorRepresentation::UpdateEllipsoidDrawPointIndexOrders() {
	int i = 0, j = 0, w = 2 * this->slices, h = this->slices;
	EllipsoidDrawPointIndexOrders->Reserve(w * h);
	for (; i < h - 1; i++) {
		for (j = 0; j < w - 1; j++) {
			EllipsoidDrawPointIndexOrders->AddTuple3(i * w + j, i * w + j + 1, (i + 1) * w + j + 1);
			EllipsoidDrawPointIndexOrders->AddTuple3(i * w + j, (i + 1) * w + j + 1, (i + 1) * w + j);
			//drawSlice(mx[i * w + j], mx[i * w + j + 1], mx[(i + 1) * w + j + 1], mx[(i + 1) * w + j], mode);
		}
		EllipsoidDrawPointIndexOrders->AddTuple3(i * w + j, i * w, (i + 1) * w);
		EllipsoidDrawPointIndexOrders->AddTuple3(i * w + j, (i + 1) * w, (i + 1) * w + j);
		//drawSlice(mx[i * w + j], mx[i * w], mx[(i + 1) * w], mx[(i + 1) * w + j], mode);
	}
}


IGAME_NAMESPACE_END
