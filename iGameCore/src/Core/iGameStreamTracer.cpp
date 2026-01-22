#include<iGameStreamTracer.h>
#include <iGameThreadPool.h>
std::vector<iGame::Vector3f> iGameStreamTracer::seedTest(iGameManager::Model* model) {
	auto HexMesh = iGameHexMesh::SafeDownCast(model->Mesh);
	int numOfPoints = HexMesh->GetNumberOfPoints();
	std::vector<iGame::Vector3f> tem;
	for (int i = 0; i < numOfPoints; i += 30)
	{
		Point a = HexMesh->GetPoint(igIndex(i));
		tem.emplace_back(a);

	}
	return tem;
}
std::vector<iGame::Vector3f> iGameStreamTracer::seedGenerate(iGameManager::Model* model, int control, float proportion, int numOfseed) {
	auto HexMesh = iGameHexMesh::SafeDownCast(model->Mesh);
	int numOfPoints = HexMesh->GetNumberOfPoints();
	std::vector<iGame::Vector3f> tem;
	Point first = HexMesh->GetPoint(igIndex(0));
	float maxPosition[3] = { first[0],first[1],first[2] };
	float minPosition[3] = { first[0],first[1],first[2] };
	for (int i = 1; i < numOfPoints; i++)
	{
		Point a = HexMesh->GetPoint(igIndex(i));
		for (int j = 0; j < 3; j++)
		{
			maxPosition[j] = (maxPosition[j] > a[j]) ? maxPosition[j] : a[j];
			minPosition[j] = (minPosition[j] < a[j]) ? minPosition[j] : a[j];
		}
	}
	//std::cout << "max is" << maxPosition[0] << " "<<maxPosition[1] << " " << maxPosition[2] << std::endl;
	//std::cout << "min is" << minPosition[0] << " " << minPosition[1] << " " << minPosition[2] << std::endl;
	float lengthX = maxPosition[0] - minPosition[0];
	float lengthY = maxPosition[1] - minPosition[1];
	float lengthZ = maxPosition[2] - minPosition[2];
	float num = sqrt(numOfseed) - 1;
	for (int i = 0; i < num; i++)
	{
		for (int j = 0; j < num; j++)
		{
			float step = 1 / num;
			switch (control)
			{
			case 0:
			{
				tem.emplace_back(iGame::Vector3f(minPosition[0] + proportion * lengthX, minPosition[1] + i * step * lengthY, minPosition[2] + j * step * lengthZ));
				break;
			}
			case 1:
			{
				tem.emplace_back(iGame::Vector3f(minPosition[0] + i * step * lengthX, minPosition[1] + j * step * lengthY, minPosition[2] + proportion * lengthZ));
				break;
			}
			case 2:
			{
				tem.emplace_back(iGame::Vector3f(minPosition[0] + i * step * lengthX, minPosition[1] + proportion * lengthY, minPosition[2] + j * step * lengthZ));
				break;
			}
			default:break;
			}
		}
	}
	return tem;
}
std::vector<iGame::Vector3f> iGameStreamTracer::streamSeedGenerate(iGameManager::Model* model, int control, float proportion, int numOfseed) {
	auto HexMesh = iGameHexMesh::SafeDownCast(model->Mesh);
	int numOfPoints = HexMesh->GetNumberOfPoints();
	std::vector<iGame::Vector3f> tem;
	Point first = HexMesh->GetPoint(igIndex(0));
	float maxPosition[3] = { first[0],first[1],first[2] };
	float minPosition[3] = { first[0],first[1],first[2] };
	for (int i = 1; i < numOfPoints; i++)
	{
		Point a = HexMesh->GetPoint(igIndex(i));
		for (int j = 0; j < 3; j++)
		{
			maxPosition[j] = (maxPosition[j] > a[j]) ? maxPosition[j] : a[j];
			minPosition[j] = (minPosition[j] < a[j]) ? minPosition[j] : a[j];
		}
	}
	//std::cout << "max is" << maxPosition[0] << " "<<maxPosition[1] << " " << maxPosition[2] << std::endl;
	//std::cout << "min is" << minPosition[0] << " " << minPosition[1] << " " << minPosition[2] << std::endl;
	float lengthX = maxPosition[0] - minPosition[0];
	float lengthY = maxPosition[1] - minPosition[1];
	float lengthZ = maxPosition[2] - minPosition[2];
	float num = numOfseed;
	for (int i = 0; i < num; i++)
	{

		float step = 1 / num;
		switch (control)
		{
		case 0:
		{
			tem.emplace_back(iGame::Vector3f(minPosition[0] + proportion * lengthX, minPosition[1] + i * step * lengthY, minPosition[2] + 0.5 * lengthZ));
			break;
		}
		case 1:
		{
			tem.emplace_back(iGame::Vector3f(minPosition[0] + i * step * lengthX, minPosition[1] + 0.5 * lengthY, minPosition[2] + proportion * lengthZ));
			break;
		}
		case 2:
		{
			tem.emplace_back(iGame::Vector3f(minPosition[0] + i * step * lengthX, minPosition[1] + proportion * lengthY, minPosition[2] + 0.5 * lengthZ));
			break;
		}
		default:break;
		}

	}
	return tem;
}
std::vector<std::vector<float>> iGameStreamTracer::showStreamLine(std::vector<iGame::Vector3f>seed, iGameManager::Model* model, std::string vectorName, std::vector<std::vector<float>>& streamColor, float lengOfStreamLine, float lengthOfStep, float terminalSpeed)
{
	auto HexMesh = iGameHexMesh::SafeDownCast(model->Mesh);
	streamColor.clear();
	streamColor.resize(seed.size());
	std::vector<std::vector<float>> tem(seed.size());
	if (model == nullptr)return tem;
	std::vector<iGame::Vector3f>_vector;
	int numOfPoints = HexMesh->GetNumberOfPoints();
	clock_t time1 = clock();
	auto PointData = model->DataSet->GetPointData();
	auto Vector = PointData->GetVectors(vectorName);
	int component = Vector->GetNumberOfComponents();
	for (size_t i = 0; i < numOfPoints; i++)
	{
		float v[8] = { 0.0f };
		Vector->GetTupleF(i, v);
		_vector.emplace_back(iGame::Vector3f(v[0], v[1], v[2]));
	}
	//std::cout << clock() - time1 << std::endl;
	//clock_t time1 = clock();
	iGameThreadPool* tp = iGameThreadPool::Instance();

	std::vector<std::future<void>> result(seed.size());

	auto func = [&](int i)->void {
		//std::cout << i << " start\n";
		//auto time1 = clock();
		int steps = 2000;
		auto& _coord = seed[i];
		tem[i].emplace_back(_coord[0]);
		tem[i].emplace_back(_coord[1]);
		tem[i].emplace_back(_coord[2]);
		bool inside = true;
		bool flag = true;
		igIndex flag1 = -1;
		float length = 0;
		while (flag && length < lengOfStreamLine && steps-->0) {
			inside = false;
			flag = false;
			bool check = false;
			auto temV = interpolationVector2(_coord, inside, flag1, model, vectorName, _vector, terminalSpeed);
			iGame::Vector3f k1 = lengthOfStep * temV;
			streamColor[i].emplace_back(temV[0]);
			streamColor[i].emplace_back(temV[1]);
			streamColor[i].emplace_back(temV[2]);
			if (inside) { flag = true; inside = false; }
			iGame::Vector3f k2 = lengthOfStep * interpolationVector2(_coord + k1 / 2.0f, inside, flag1, model, vectorName, _vector, terminalSpeed);
			if (inside) { flag = true; inside = false; }

			iGame::Vector3f k3 = lengthOfStep * interpolationVector2(_coord + k2 / 2.0f, inside, flag1, model, vectorName, _vector, terminalSpeed);
			if (inside) { flag = true; inside = false; }

			iGame::Vector3f k4 = lengthOfStep
				* interpolationVector2(_coord + k3, inside, flag1, model, vectorName, _vector, terminalSpeed);
			if (inside) { flag = true; inside = false; }
			if (flag)
				_coord = _coord + k1 / 6.0f + k2 / 3.0f + k3 / 3.0f + k4 / 6;
			float value = (k1 / 6.0f + k2 / 3.0f + k3 / 3.0f + k4 / 6).Length();
			length += value;
			tem[i].emplace_back(_coord[0]);
			tem[i].emplace_back(_coord[1]);
			tem[i].emplace_back(_coord[2]);
			temV = interpolationVector2(_coord, inside, flag1, model, vectorName, _vector, terminalSpeed);
			streamColor[i].emplace_back(temV[0]);
			streamColor[i].emplace_back(temV[1]);
			streamColor[i].emplace_back(temV[2]);
			if (!flag) { continue; }
			if (length < lengOfStreamLine && steps != 0) {
				tem[i].emplace_back(_coord[0]);
				tem[i].emplace_back(_coord[1]);
				tem[i].emplace_back(_coord[2]);
			}

		}
		//std::cout << i << "end" <<clock()-time1<< std::endl;
		};

	for (int i = 0; i < seed.size(); i++)
	{
		result[i] = tp->Commit(func, i);
	}
	//result[41] = tp->Commit(func, 41);
	//result[41].wait();
	for (int i = 0; i < seed.size(); i++) {
		result[i].wait();
	}

	//	std::cout << "time: " << clock() - time1 << std::endl;
	return tem;
}
iGame::Vector3f iGameStreamTracer::interpolationVector(iGame::Vector3f coord, bool& inside, igIndex& VolumeId, iGameManager::Model* model, std::string vectorName, std::vector<iGame::Vector3f>_vector) {//插值运算
	auto HexMesh = iGameHexMesh::SafeDownCast(model->Mesh);
	iGame::Vector3f finnal;
	std::vector<igIndex> tem;
	if (VolumeId == -1) {
		//if (true) { 
		int numOfPoints = HexMesh->GetNumberOfPoints();
		int numOfVolumes = HexMesh->GetNumberOfVolumes();
		for (int i = 0; i < numOfPoints; i++)
		{
			Point a = HexMesh->GetPoint(i);
			if (a == coord) {
				return _vector[i];
			}
		}
		for (int i = 0; i < numOfVolumes; i++)
		{
			tem.emplace_back(i);
		}
	}
	else {
		Links link = HexMesh->GetVolumeNeighborVolumes(VolumeId);
		for (int i = 0; i < link.Size; i++)
		{
			tem.emplace_back(link[i]);
		}
		tem.emplace_back(VolumeId);
	}
	VolumeId = -1;
	for (auto& c : tem) {
		if (HexMesh == nullptr) {
			return iGame::Vector3f(0, 0, 0);
		}
		int contactPointNum = 0;
		iGameVolume volume = HexMesh->GetVolume(c);
		for (int i = 0; i < 6; i++)
		{
			auto f = HexMesh->GetFace(volume.f(i));
			for (int j = 0; j < 4; j = j + 2)
			{
				auto& v0 = HexMesh->GetPoint(f.v((j) % 4));
				auto& v1 = HexMesh->GetPoint(f.v((j + 1) % 4));
				auto& v2 = HexMesh->GetPoint(f.v((j + 2) % 4));
				if (checkContact(coord, v0, v1, v2))
					contactPointNum++;
			}

		}
		if (contactPointNum % 2 == 1)
		{
			inside = true;
			VolumeId = c;
			break;
		}
	}
	if (!inside) { return iGame::Vector3f(0, 0, 0); }
	std::vector<Point>v(8);
	iGameVolume volume = HexMesh->GetVolume(VolumeId);
	for (int i = 0; i < 8; i++)
	{
		v[i] = HexMesh->GetPoint(volume.v(i));
	}
	std::vector<float>dis;
	if (isInside(coord, v[0], v[2], v[3], v[7], dis)) {
		iGame::Vector3f vec0 = _vector[volume.v(0)];
		iGame::Vector3f vec1 = _vector[volume.v(2)];
		iGame::Vector3f vec2 = _vector[volume.v(3)];
		iGame::Vector3f vec3 = _vector[volume.v(7)];
		finnal = vec0 * dis[0] + vec1 * dis[1] + vec2 * dis[2] + vec3 * dis[3];
	}
	else if (isInside(coord, v[0], v[1], v[2], v[5], dis)) {
		iGame::Vector3f vec0 = _vector[volume.v(0)];
		iGame::Vector3f vec1 = _vector[volume.v(1)];
		iGame::Vector3f vec2 = _vector[volume.v(2)];
		iGame::Vector3f vec3 = _vector[volume.v(5)];
		finnal = vec0 * dis[0] + vec1 * dis[1] + vec2 * dis[2] + vec3 * dis[3];
	}
	else if (isInside(coord, v[2], v[5], v[6], v[7], dis)) {
		iGame::Vector3f vec0 = _vector[volume.v(2)];
		iGame::Vector3f vec1 = _vector[volume.v(5)];
		iGame::Vector3f vec2 = _vector[volume.v(6)];
		iGame::Vector3f vec3 = _vector[volume.v(7)];
		finnal = vec0 * dis[0] + vec1 * dis[1] + vec2 * dis[2] + vec3 * dis[3];
	}
	else if (isInside(coord, v[0], v[4], v[5], v[7], dis)) {
		iGame::Vector3f vec0 = _vector[volume.v(0)];
		iGame::Vector3f vec1 = _vector[volume.v(4)];
		iGame::Vector3f vec2 = _vector[volume.v(5)];
		iGame::Vector3f vec3 = _vector[volume.v(7)];
		finnal = vec0 * dis[0] + vec1 * dis[1] + vec2 * dis[2] + vec3 * dis[3];
	}
	else if (isInside(coord, v[0], v[2], v[5], v[7], dis)) {
		iGame::Vector3f vec0 = _vector[volume.v(0)];
		iGame::Vector3f vec1 = _vector[volume.v(2)];
		iGame::Vector3f vec2 = _vector[volume.v(5)];
		iGame::Vector3f vec3 = _vector[volume.v(7)];
		finnal = vec0 * dis[0] + vec1 * dis[1] + vec2 * dis[2] + vec3 * dis[3];
	}
	else {
		inside = false;
		return iGame::Vector3f(0, 0, 0);
	}
	return finnal;
}
iGame::Vector3f iGameStreamTracer::interpolationVector2(iGame::Vector3f coord, bool& inside, igIndex& VolumeId, iGameManager::Model* model, std::string vectorName, std::vector<iGame::Vector3f>_vector, float terminalSpeed) {//插值运算
	auto HexMesh = iGameHexMesh::SafeDownCast(model->Mesh);
	iGame::Vector3f finnal = iGame::Vector3f(0, 0, 0);
	std::vector<igIndex> tem;
	if (VolumeId == -1) {
		//if (true) { 
		int numOfPoints = HexMesh->GetNumberOfPoints();
		int numOfVolumes = HexMesh->GetNumberOfVolumes();
		for (int i = 0; i < numOfPoints; i++)
		{
			Point a = HexMesh->GetPoint(i);
			if (a == coord) {
				return _vector[i];
			}
		}
		for (int i = 0; i < numOfVolumes; i++)
		{
			tem.emplace_back(i);
		}
	}
	else {
		Links link = HexMesh->GetVolumeNeighborVolumes(VolumeId);
		for (int i = 0; i < link.Size; i++)
		{
			tem.emplace_back(link[i]);
		}
		tem.emplace_back(VolumeId);
	}
	VolumeId = -1;
	for (auto& c : tem) {
		if (HexMesh == nullptr) {
			return finnal;
		}
		int contactPointNum = 0;
		iGameVolume volume = HexMesh->GetVolume(c);
		for (int i = 0; i < 6; i++)
		{
			auto f = HexMesh->GetFace(volume.f(i));
			for (int j = 0; j < 4; j = j + 2)
			{
				auto& v0 = HexMesh->GetPoint(f.v((j) % 4));
				auto& v1 = HexMesh->GetPoint(f.v((j + 1) % 4));
				auto& v2 = HexMesh->GetPoint(f.v((j + 2) % 4));
				if (checkContact(coord, v0, v1, v2))
					contactPointNum++;
			}

		}
		if (contactPointNum % 2 == 1)
		{
			inside = true;
			VolumeId = c;
			break;
		}
	}
	if (!inside) { return finnal; }
	std::vector<Point>v(8);
	iGameVolume volume = HexMesh->GetVolume(VolumeId);
	for (int i = 0; i < 8; i++)
	{
		v[i] = HexMesh->GetPoint(volume.v(i));
	}
	double params[3] = { 0.5,0.5,0.5 };
	double derivs[24];
	double pcoords[3];
	int diagonals[4][2] = { { 0, 6 }, { 1, 7 }, { 2, 4 }, { 3, 5 } };
	double longestDiagonal = 0;
	double weights[8];
	for (int i = 0; i < 4; i++)
	{

		double d2 = (v[diagonals[i][0]] - v[diagonals[i][1]]).Length();
		if (longestDiagonal < d2)
		{
			longestDiagonal = d2;
		}
	}
	double volumeBound = longestDiagonal * std::sqrt(longestDiagonal);
	double determinantTolerance = 1e-20 < .00001 * volumeBound ? 1e-20 : .00001 * volumeBound;
	pcoords[0] = pcoords[1] = pcoords[2] = 0.5;
	int iteration, converged = 0;
	for (iteration = 0; !converged && (iteration < 10); iteration++)
	{
		InterpolationFunctions(pcoords, weights);
		InterpolationDerivs(pcoords, derivs);

		double fcol[3] = { 0, 0, 0 }, rcol[3] = { 0, 0, 0 }, scol[3] = { 0, 0, 0 },
			tcol[3] = { 0, 0, 0 };
		for (int i = 0; i < 8; i++)
		{
			for (int j = 0; j < 3; j++)
			{

				fcol[j] += v[i][j] * weights[i];
				rcol[j] += v[i][j] * derivs[i];
				scol[j] += v[i][j] * derivs[i + 8];
				tcol[j] += v[i][j] * derivs[i + 16];
			}
		}
		for (int i = 0; i < 3; i++)
		{
			fcol[i] -= coord[i];
		}
		double d = Determinant3x3(rcol, scol, tcol);
		if (fabs(d) < determinantTolerance)
		{
			inside = false;
			return finnal;
		}
		pcoords[0] = params[0] - Determinant3x3(fcol, scol, tcol) / d;
		pcoords[1] = params[1] - Determinant3x3(rcol, fcol, tcol) / d;
		pcoords[2] = params[2] - Determinant3x3(rcol, scol, fcol) / d;
		if (((fabs(pcoords[0] - params[0])) < 1.e-05) &&
			((fabs(pcoords[1] - params[1])) < 1.e-05) &&
			((fabs(pcoords[2] - params[2])) < 1.e-05))
		{
			converged = 1;
		}
		else if ((fabs(pcoords[0]) > 10000) || (fabs(pcoords[1]) > 10000) ||
			(fabs(pcoords[2]) > 10000))
		{
			inside = false;
			return finnal;
		}

		//  if not converged, repeat
		else
		{
			params[0] = pcoords[0];
			params[1] = pcoords[1];
			params[2] = pcoords[2];
		}
	}
	if (!converged) {
		inside = false;
		return finnal;
	}
	InterpolationFunctions(pcoords, weights);
	for (size_t i = 0; i < 8; i++)
	{

		finnal += _vector[volume.v(i)] * weights[i];
	}
	if (finnal.Length() < terminalSpeed) { inside = false; }
	return finnal;
}
bool iGameStreamTracer::isInside(iGame::Vector3f coord, iGame::Vector3f v0, iGame::Vector3f v1, iGame::Vector3f v2, iGame::Vector3f v3, std::vector<float>& dis) {
	int contact_num = 0;
	dis.clear();
	if (checkContact(coord, v0, v1, v3)) contact_num++;
	if (checkContact(coord, v0, v2, v3)) contact_num++;
	if (checkContact(coord, v0, v1, v2)) contact_num++;
	if (checkContact(coord, v2, v1, v3)) contact_num++;
	if (contact_num % 2 == 1) {
		dis.emplace_back(pointToFaceDis(coord, v1, v2, v3) / pointToFaceDis(iGame::Vector3f(v0[0], v0[1], v0[2]), v1, v2, v3));
		dis.emplace_back(pointToFaceDis(coord, v0, v2, v3) / pointToFaceDis(iGame::Vector3f(v1[0], v1[1], v1[2]), v0, v2, v3));
		dis.emplace_back(pointToFaceDis(coord, v1, v0, v3) / pointToFaceDis(iGame::Vector3f(v2[0], v2[1], v2[2]), v1, v0, v3));
		dis.emplace_back(pointToFaceDis(coord, v1, v2, v0) / pointToFaceDis(iGame::Vector3f(v3[0], v3[1], v3[2]), v1, v2, v0));
		return true;
	}
	return false;
}
void iGameStreamTracer::InterpolationFunctions(const double pcoords[3], double sf[8]) {
	double rm, sm, tm;

	rm = 1. - pcoords[0];
	sm = 1. - pcoords[1];
	tm = 1. - pcoords[2];

	const auto rmXsm = rm * sm;
	const auto p0Xsm = pcoords[0] * sm;
	const auto p0Xp1 = pcoords[0] * pcoords[1];
	const auto rmXp1 = rm * pcoords[1];

	sf[0] = rmXsm * tm;
	sf[1] = p0Xsm * tm;
	sf[2] = p0Xp1 * tm;
	sf[3] = rmXp1 * tm;
	sf[4] = rmXsm * pcoords[2];
	sf[5] = p0Xsm * pcoords[2];
	sf[6] = p0Xp1 * pcoords[2];
	sf[7] = rmXp1 * pcoords[2];
}
void iGameStreamTracer::InterpolationDerivs(const double pcoords[3], double derivs[24])
{
	double rm, sm, tm;

	rm = 1. - pcoords[0];
	sm = 1. - pcoords[1];
	tm = 1. - pcoords[2];

	// r-derivatives
	derivs[0] = -sm * tm;
	derivs[1] = -derivs[0];
	derivs[2] = pcoords[1] * tm;
	derivs[3] = -derivs[2];
	derivs[4] = -sm * pcoords[2];
	derivs[5] = -derivs[4];
	derivs[6] = pcoords[1] * pcoords[2];
	derivs[7] = -derivs[6];

	// s-derivatives
	derivs[8] = -rm * tm;
	derivs[9] = -pcoords[0] * tm;
	derivs[10] = -derivs[9];
	derivs[11] = -derivs[8];
	derivs[12] = -rm * pcoords[2];
	derivs[13] = -pcoords[0] * pcoords[2];
	derivs[14] = -derivs[13];
	derivs[15] = -derivs[12];

	// t-derivatives
	derivs[16] = -rm * sm;
	derivs[17] = -pcoords[0] * sm;
	derivs[18] = -pcoords[0] * pcoords[1];
	derivs[19] = -rm * pcoords[1];
	derivs[20] = -derivs[16];
	derivs[21] = -derivs[17];
	derivs[22] = -derivs[18];
	derivs[23] = -derivs[19];
}
double iGameStreamTracer::Determinant3x3(const double c1[3], const double c2[3], const double c3[3])
{
	return c1[0] * c2[1] * c3[2] + c2[0] * c3[1] * c1[2] + c3[0] * c1[1] * c2[2] -
		c1[0] * c3[1] * c2[2] - c2[0] * c1[1] * c3[2] - c3[0] * c2[1] * c1[2];
}
float iGameStreamTracer::pointToFaceDis(iGame::Vector3f coord, iGame::Vector3f v0, iGame::Vector3f v1, iGame::Vector3f v2) {
	iGame::Vector3f a(v0[0], v0[1], v0[2]);
	iGame::Vector3f b(v1[0], v1[1], v1[2]);
	iGame::Vector3f c(v2[0], v2[1], v2[2]);
	iGame::Vector3f ab = b - a;
	iGame::Vector3f ac = c - a;
	iGame::Vector3f normal = ab.Cross(ac);
	iGame::Vector3f pa = coord - a;
	return abs((pa.Dot(normal))) / normal.Length();
}
bool iGameStreamTracer::checkContact(iGame::Vector3f coord, iGame::Vector3f v0, iGame::Vector3f v1, iGame::Vector3f v2) {
	iGame::Vector3f p0(v0[0], v0[1], v0[2]);
	iGame::Vector3f p1(v1[0], v1[1], v1[2]);
	iGame::Vector3f p2(v2[0], v2[1], v2[2]);
	iGame::Vector3f d(1, 1, 1);
	iGame::Vector3f e1 = p1 - p0;
	iGame::Vector3f e2 = p2 - p0;
	iGame::Vector3f s = coord - p0;
	iGame::Vector3f s1 = d.Cross(e2);
	iGame::Vector3f s2 = s.Cross(e1);
	float t = s2.Dot(e2) / (s1.Dot(e1));
	float b1 = s1.Dot(s) / (s1.Dot(e1));
	float b2 = s2.Dot(d) / (s1.Dot(e1));
	if (t > 0 && b1 > 0 && b2 > 0 && (1 - b1 - b2) > 0)
		return true;
	return false;
}