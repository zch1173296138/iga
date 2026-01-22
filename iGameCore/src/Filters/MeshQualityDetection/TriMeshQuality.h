/**
 * @class   TriMeshQuality
 * @brief
 */
#ifndef TriMeshQuality_h
#define TriMeshQuality_h

#include <iGameTriMesh.h>
#include "SimpleMeshMath.h"
IGAME_NAMESPACE_BEGIN
class iGameTriMesh;
class TriMeshQuality :public SimpleMeshMath {
public:
	TriMeshQuality(iGameTriMesh* _mesh) :mesh(_mesh) {}
	~TriMeshQuality() {}
	// 面积 range : [0, MAX], acceptable range [0, MAX]
	inline float GetFaceArea(igIndex fh) {

		auto f = mesh->GetFace(fh);
		auto v0 = mesh->GetPoint(f.v(0));
		auto v1 = mesh->GetPoint(f.v(1));
		auto v2 = mesh->GetPoint(f.v(2));
		return  CrossProduct(v1 - v0, v2 - v0).Norm() * 0.5;
	}

	// 最大角, range : [0, 180], acceptable range [60, 90], unit cube : 60
	inline float GetFaceMaxAngle(igIndex fh) {
		auto f = mesh->GetFace(fh);
		iGame::Vector3f v[3];
		for (int i = 0; i < 3; i++) {
			v[i] = mesh->GetPoint(f.v(i));
		}
		float ret = -180.0;
		for (int i = 0; i < 3; i++) {
			int j = (i + 1) % 3;
			int k = (i + 2) % 3;
			ret = std::max(ret, GetInternalAnglesOfVertex(v[k], v[i], v[j]));
		}
		return ret;
	}

	// 最小角, range : [0, 180], acceptable range [30, 60], unit cube : 60
	inline float GetFaceMinAngle(igIndex fh) {
		auto f = mesh->GetFace(fh);
		iGame::Vector3f v[3];
		for (int i = 0; i < 3; i++) {
			v[i] = mesh->GetPoint(f.v(i));
		}
		float ret = 360.0;
		for (int i = 0; i < 3; i++) {
			int j = (i + 1) % 3;
			int k = (i + 2) % 3;
			ret = std::min(ret, GetInternalAnglesOfVertex(v[k], v[i], v[j]));
		}
		return ret;
	}

	// 雅可比, range : [0, MAX], acceptable range [0, MAX], unit cube : 1
	inline float GetFaceJacobian(igIndex fh) {
		auto f = mesh->GetFace(fh);
		Point edge[3];
		edge[0] = mesh->GetPoint(f.v(1)) - mesh->GetPoint(f.v(0));
		edge[1] = mesh->GetPoint(f.v(2)) - mesh->GetPoint(f.v(0));
		edge[2] = mesh->GetPoint(f.v(2)) - mesh->GetPoint(f.v(1));
		auto first = edge[1] - edge[0];
		auto second = edge[2] - edge[0];

		auto cross = CrossProduct(first, second);
		auto jacobian = cross.Norm();

		double MaxEdgeLengthProduct;
		MaxEdgeLengthProduct = std::max(edge[0].Norm() * edge[1].Norm(),
			std::max(edge[1].Norm() * edge[2].Norm(), edge[0].Norm() * edge[2].Norm()));
		jacobian *= (2 / sqrt(3));
		jacobian /= MaxEdgeLengthProduct;
		return jacobian;

	}

	// 纵横比 , range : [1, MAX], acceptable range [1, 1.3], unit cube : 1
	inline float GetFaceAspectRatio(igIndex fh) {
		auto f = mesh->GetFace(fh);
		std::vector<float>v(3);
		v[0] = (mesh->GetPoint(f.v(1)) - mesh->GetPoint(f.v(0))).Norm();
		v[1] = (mesh->GetPoint(f.v(2)) - mesh->GetPoint(f.v(1))).Norm();
		v[2] = (mesh->GetPoint(f.v(0)) - mesh->GetPoint(f.v(2))).Norm();
		return (*std::max_element(v.begin(), v.end())) * (v[0] + v[1] + v[2]) / (4 * sqrt(3) * this->GetFaceArea(fh));
	}

	// 长宽比 , range : [1, MAX], acceptable range [1, 1.3], unit cube : 1
	inline float GetFaceEdgeRatio(igIndex fh) {
		auto f = mesh->GetFace(fh);
		std::vector<float>v(3);
		v[0] = (mesh->GetPoint(f.v(1)) - mesh->GetPoint(f.v(0))).Norm();
		v[1] = (mesh->GetPoint(f.v(2)) - mesh->GetPoint(f.v(1))).Norm();
		v[2] = (mesh->GetPoint(f.v(0)) - mesh->GetPoint(f.v(2))).Norm();
		return *std::max_element(v.begin(), v.end()) / *std::min_element(v.begin(), v.end());
	}

private:
	iGameTriMesh* mesh{ nullptr };
};
IGAME_NAMESPACE_END
#endif TriMeshQuality_h
