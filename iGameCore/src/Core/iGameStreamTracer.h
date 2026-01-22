#pragma once
#include<iGameManager.h>
#include<iGameVectorD.h>
#include<set>
using namespace iGame;
class iGameStreamTracer {
public:
	iGameStreamTracer() {};
	std::vector<iGame::Vector3f> seedTest(iGameManager::Model* model);
	std::vector<iGame::Vector3f> seedGenerate(iGameManager::Model* model, int control, float proportion, int numOfseed);
	std::vector<iGame::Vector3f> streamSeedGenerate(iGameManager::Model* model, int control, float proportion, int numOfseed);
	std::vector<std::vector<float>> showStreamLine(std::vector<iGame::Vector3f>seed, iGameManager::Model* model, std::string vectorName, std::vector<std::vector<float>>& streamColor, float lengthOfStreamLine, float lengthOfStep, float terminalSpeed);
private:
	iGame::Vector3f interpolationVector(iGame::Vector3f coord, bool& inside, igIndex& VolumeId, iGameManager::Model* model, std::string vectorName, std::vector<iGame::Vector3f>_vector);
	iGame::Vector3f interpolationVector2(iGame::Vector3f coord, bool& inside, igIndex& VolumeId, iGameManager::Model* model, std::string vectorName, std::vector<iGame::Vector3f>_vector, float terminal);
	bool isInside(iGame::Vector3f coord, iGame::Vector3f v0, iGame::Vector3f v1, iGame::Vector3f v2, iGame::Vector3f v3, std::vector<float>& dis);
	void iGameStreamTracer::InterpolationFunctions(const double pcoords[3], double sf[8]);
	void iGameStreamTracer::InterpolationDerivs(const double pcoords[3], double derivs[24]);
	float pointToFaceDis(iGame::Vector3f coord, iGame::Vector3f v0, iGame::Vector3f v1, iGame::Vector3f v2);
	double iGameStreamTracer::Determinant3x3(const double c1[3], const double c2[3], const double c3[3]);
	bool checkContact(iGame::Vector3f coord, iGame::Vector3f v0, iGame::Vector3f v1, iGame::Vector3f v2);

};