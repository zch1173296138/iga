#ifndef iGameAbstractPointLocator_h
#define iGameAbstractPointLocator_h

#include "iGameLocator.h"
#include "iGameIdArray.h"
#include "iGameBox3.h"

IGAME_NAMESPACE_BEGIN
class iGameAbstractPointLocator : public iGameLocator {
	iGameDefineNewObjectMacro(iGameAbstractPointLocator, iGameLocator)
public:

	virtual igIndex FindClosestPoint(const Vector3d x) = 0;
	igIndex FindClosestPoint(double x, double y, double z) 
	{
		Vector3d xyz;

		xyz[0] = x;
		xyz[1] = y;
		xyz[2] = z;
		return this->FindClosestPoint(xyz);
	}

	virtual igIndex FindClosestPointWithinRadius(
		double radius, const Vector3d x, double& dist2) = 0;

	virtual void FindPointsWithinRadius(
		double radius, const Vector3d x, iGameIdArray* result) = 0;
	void FindPointsWithinRadius(double radius,
		double x, double y, double z, iGameIdArray* result)
	{
		Vector3d p;
		p[0] = x;
		p[1] = y;
		p[2] = z;
		this->FindPointsWithinRadius(radius, p, result);
	}

	virtual void FindPointsWithinBox(const Box3d box, iGameIdArray* result) = 0;

	virtual Box3d GetBounds() { return this->Bounds; }

protected:
	iGameAbstractPointLocator() {}
	~iGameAbstractPointLocator() {}

	Box3d Bounds;            // bounds of points
	igIndex NumberOfBoxes;   // total size of locator
};

IGAME_NAMESPACE_END
#endif