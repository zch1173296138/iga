#include"iGamePickItem.h"
IGAME_NAMESPACE_BEGIN

igIndex iGamePickItem::PickPointWithNearstPosition(float x, float y, float z)
{
	this->ret = -1;
	if (DataSet == nullptr) {
		igDebug("error! no data to search!");
		return this->ret;
	}
	Point curPos(x, y, z);
	auto Points = DataSet->GetPoints();
	int PointNum = DataSet->GetNumberOfPoints();
	float dist = 0.0;
	float minDist = 1e9;
	Point p;
	for (int i = 0; i < PointNum; i++) {
		p = Points->GetPoint(i);
		dist = (curPos - p).Norm();
		if (dist > epsilon)continue;
		if (dist < minDist) {
			this->ret = i;
			minDist = dist;
		}
	}
	return this->ret;
}
igIndex iGamePickItem::PickPointWithNearstRay(Point startPoint, Vector3f dir)
{
	this->ret = -1;
	if (DataSet == nullptr) {
		igDebug("error! no data to search!");
		return this->ret;
	}
	auto Points = DataSet->GetPoints();
	int PointNum = DataSet->GetNumberOfPoints();
	float dist = 0.0;
	float minDeep = 1e9;
	float deep = 0;
	Point p;
	for (int i = 0; i < PointNum; i++) {
		p = Points->GetPoint(i);
		deep = (p - startPoint).Dot(dir);
		if (deep<0 || deep > minDeep) {
			continue;
		}
		dist = (p - startPoint - deep * dir).Norm();
		//dist = point2LineDis(startPoint, startPoint + dir, p);
		//std::cout << dist << '\n';
		if (dist < epsilon) {
			this->ret = i;
			minDeep = deep;
		}
	}
	return this->ret;
}
float iGamePickItem::point2LineDis(Vector3f point1, Vector3f point2, Vector3f point0) {


	Vector3f normal = (point1 - point2).Normalized();

	Vector3f normal01 = (point1 - point0).Normalized();
	Vector3f normal02 = (point2 - point0).Normalized();

	float cross_x = normal01[1] * normal02[2] - normal02[1] * normal01[2];
	float cross_y = normal02[0] * normal01[2] - normal02[2] * normal01[0];
	float cross_z = normal01[0] * normal02[1] - normal01[1] * normal02[0];
	float cross_length = sqrt(cross_x * cross_x + cross_y * cross_y + cross_z * cross_z);
	float dx = (point2 - point1)[0];
	float dy = (point2 - point1)[1];
	float dz = (point2 - point1)[2];
	float qb_length = sqrt(dx * dx + dy * dy + dz * dz);

	float ds = cross_length / qb_length;
	return ds;

}
void iGamePickItem::PickPointWithFrame(std::vector<Vector4f>planes, iGameIntArray* ret)
{
	if (DataSet == nullptr) {
		igDebug("error! no data to search!");
		return;
	}
}
IGAME_NAMESPACE_END