/**
 * @class   QuadMeshQuality
 * @brief
 */
#ifndef QuadMeshQuality_h
#define QuadMeshQuality_h

#include"SimpleMeshMath.h"
#include "iGameQuadMesh.h"

IGAME_NAMESPACE_BEGIN

class QuadMeshQuality :public SimpleMeshMath {
public:
	QuadMeshQuality(iGameQuadMesh* _mesh) :mesh(_mesh) {}
	~QuadMeshQuality() {}
	// 面积 range : [0, MAX], acceptable range [0, MAX]
	inline float GetFaceArea(igIndex fh) {
		auto f = mesh->GetFace(fh);
		auto v0 = mesh->GetPoint(f.v(0));
		auto v1 = mesh->GetPoint(f.v(1));
		auto v2 = mesh->GetPoint(f.v(2));
		auto v3 = mesh->GetPoint(f.v(3));
		return  CrossProduct(v2 - v0, v3 - v0).Norm() * 0.5 + CrossProduct(v1 - v0, v2 - v0).Norm() * 0.5;
	}

	// 最大角, range : [0, π], acceptable range [π/2, π3/4], unit cube : π/2
	inline float GetFaceMaxAngle(igIndex fh) {
		auto f = mesh->GetFace(fh);
		iGame::Vector3f v[4];
		for (int i = 0; i < 4; i++) {
			v[i] = mesh->GetPoint(f.v(i));
		}
		float ret = -180.0;
		for (int i = 0; i < 4; i++) {
			int j = (i + 1) % 4;
			int k = (i + 3) % 4;
			ret = std::max(ret, GetInternalAnglesOfVertex(v[k], v[i], v[j]));
		}
		return ret;
	}

	// 最小角, range : [0, π], acceptable range [π/4, π/2], unit cube : π/2
	inline float GetFaceMinAngle(igIndex fh) {
		auto f = mesh->GetFace(fh);
		iGame::Vector3f v[4];
		for (int i = 0; i < 4; i++) {
			v[i] = mesh->GetPoint(f.v(i));
		}
		float ret = 360.0;
		for (int i = 0; i < 4; i++) {
			int j = (i + 1) % 4;
			int k = (i + 3) % 4;
			ret = std::min(ret, GetInternalAnglesOfVertex(v[k], v[i], v[j]));
		}
		return ret;
	}

	// 雅可比, range : [0, MAX], acceptable range [0, MAX], unit cube : 1
	inline float GetFaceJacobian(igIndex fh) {
		auto f = mesh->GetFace(fh);
		Point v[4];
		for (int i = 0; i < 4; i++) {
			v[i] = mesh->GetPoint(f.v(i));
		}
		Point x_1 = (v[1] - v[0]) + (v[2] - v[3]);
		Point x_2 = (v[2] - v[1]) + (v[3] - v[0]);
		Point n_c = CrossProduct(x_1, x_2).Normalized();
		std::vector<float> alpha(4);
		alpha[0] = DotProduct(n_c, CrossProduct(v[0] - v[3], v[1] - v[0]).Normalized());
		alpha[1] = DotProduct(n_c, CrossProduct(v[1] - v[0], v[2] - v[1]).Normalized());
		alpha[2] = DotProduct(n_c, CrossProduct(v[2] - v[1], v[3] - v[2]).Normalized());
		alpha[3] = DotProduct(n_c, CrossProduct(v[3] - v[2], v[0] - v[3]).Normalized());
		return *std::min_element(alpha.begin(), alpha.end());
	}

	// 纵横比 , range : [1, MAX], acceptable range [1, 1.3], unit cube : 1
	inline float GetFaceAspectRatio(igIndex fh) {
		auto f = mesh->GetFace(fh);
		std::vector<float>v(4);
		v[0] = (mesh->GetPoint(f.v(1)) - mesh->GetPoint(f.v(0))).Norm();
		v[1] = (mesh->GetPoint(f.v(2)) - mesh->GetPoint(f.v(1))).Norm();
		v[2] = (mesh->GetPoint(f.v(3)) - mesh->GetPoint(f.v(2))).Norm();
		v[3] = (mesh->GetPoint(f.v(0)) - mesh->GetPoint(f.v(3))).Norm();
		return (*std::max_element(v.begin(), v.end())) * (v[0] + v[1] + v[2] + v[3]) / (4 * this->GetFaceArea(fh));
	}

	// 长宽比 , range : [1, MAX], acceptable range [1, 1.3], unit cube : 1
	inline float GetFaceEdgeRatio(igIndex fh) {
		auto f = mesh->GetFace(fh);
		std::vector<float>v(4);
		v[0] = (mesh->GetPoint(f.v(1)) - mesh->GetPoint(f.v(0))).Norm();
		v[1] = (mesh->GetPoint(f.v(2)) - mesh->GetPoint(f.v(1))).Norm();
		v[2] = (mesh->GetPoint(f.v(3)) - mesh->GetPoint(f.v(2))).Norm();
		v[3] = (mesh->GetPoint(f.v(0)) - mesh->GetPoint(f.v(3))).Norm();
		return *std::max_element(v.begin(), v.end()) / *std::min_element(v.begin(), v.end());
	}

	// 翘曲 , range : [0, 1], acceptable range [0, 0.7], unit cube : 0
	inline float GetFaceWarpage(igIndex fh) {
		auto f = mesh->GetFace(fh);
		Point v[4];
		for (int i = 0; i < 4; i++) {
			v[i] = mesh->GetPoint(f.v(i));
		}
		Point n0 = CrossProduct((v[0] - v[3]), (v[1] - v[0])).Normalized();
		Point n1 = CrossProduct((v[1] - v[0]), (v[2] - v[1])).Normalized();
		Point n2 = CrossProduct((v[2] - v[1]), (v[3] - v[2])).Normalized();
		Point n3 = CrossProduct((v[3] - v[2]), (v[0] - v[3])).Normalized();

		float m1 = DotProduct(n0, n2) * DotProduct(n0, n2) * DotProduct(n0, n2);
		float m2 = DotProduct(n1, n3) * DotProduct(n1, n3) * DotProduct(n1, n3);

		return 1 - std::min(m1, m2);
	}

	// 锥度, range : [0, MAX], acceptable range [0, 0.7], unit cube : 0
	inline float GetFaceTaper(igIndex fh) {
		auto f = mesh->GetFace(fh);
		Point v[4];
		for (int i = 0; i < 4; i++) {
			v[i] = mesh->GetPoint(f.v(i));
		}
		Point x_1 = (v[1] - v[0]) + (v[2] - v[3]);
		Point x_2 = (v[2] - v[1]) + (v[3] - v[0]);
		Point x_12 = (v[0] - v[1]) + (v[2] - v[3]);

		return x_12.Norm() / std::min(x_1.Norm(), x_2.Norm());
	}

	// 歪斜度 , range : [0, 1], acceptable range [0.5, 1], unit cube : 1
	inline float GetFaceSkew(igIndex fh) {
		auto f = mesh->GetFace(fh);
		Point v[4];
		for (int i = 0; i < 4; i++) {
			v[i] = mesh->GetPoint(f.v(i));
		}
		Point x_1 = (v[1] - v[0]) + (v[2] - v[3]);
		Point x_2 = (v[2] - v[1]) + (v[3] - v[0]);
		Point x_1_norm = x_1.Normalized();
		Point x_2_norm = x_2.Normalized();
		return std::abs(DotProduct(x_1_norm, x_2_norm));
	}

private:
	iGameQuadMesh* mesh;
};
IGAME_NAMESPACE_END
#endif QuadMeshQuality_h