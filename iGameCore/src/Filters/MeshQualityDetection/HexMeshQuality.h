/**
 * @class   HexMeshQuality
 * @brief
 */
#ifndef HexMeshQuality_h
#define HexMeshQuality_h

#include "SimpleMeshMath.h"
#include "iGameHexMesh.h"
IGAME_NAMESPACE_BEGIN
class HexMeshQuality :public SimpleMeshMath {
public:
	HexMeshQuality(iGameHexMesh* _mesh) :mesh(_mesh) {}
	~HexMeshQuality() {}
	// 体积
	inline float GetMeshVolume() {
		int ccnt = mesh->GetNumberOfVolumes();
		float ret = 0.0;
		for (int i = 0; i < ccnt; i++) {
			ret += GetCellVolume(i);
		}
		return ret;
	}
	inline float GetCellVolume(igIndex ch) {
		auto c = mesh->GetVolume(ch);
		auto P_0 = mesh->GetPoint(c.v(0));
		auto P_1 = mesh->GetPoint(c.v(1));
		auto P_2 = mesh->GetPoint(c.v(2));
		auto P_3 = mesh->GetPoint(c.v(3));
		auto P_4 = mesh->GetPoint(c.v(4));
		auto P_5 = mesh->GetPoint(c.v(5));
		auto P_6 = mesh->GetPoint(c.v(6));
		auto P_7 = mesh->GetPoint(c.v(7));

		auto X_1 = (P_1 - P_0) + (P_2 - P_3) + (P_5 - P_4) + (P_6 - P_7);
		auto X_2 = (P_3 - P_0) + (P_2 - P_1) + (P_7 - P_4) + (P_6 - P_5);
		auto X_3 = (P_4 - P_0) + (P_5 - P_1) + (P_6 - P_2) + (P_7 - P_3);

		return DotProduct(X_1, CrossProduct(X_2, X_3)) / 64.0;
	}

	// 锥度, range : [0, MAX], acceptable range [0, 0.5], unit cube : 0
	inline float GetCellTaper(igIndex ch) {
		auto c = mesh->GetVolume(ch);
		auto P_0 = mesh->GetPoint(c.v(0));
		auto P_1 = mesh->GetPoint(c.v(1));
		auto P_2 = mesh->GetPoint(c.v(2));
		auto P_3 = mesh->GetPoint(c.v(3));
		auto P_4 = mesh->GetPoint(c.v(4));
		auto P_5 = mesh->GetPoint(c.v(5));
		auto P_6 = mesh->GetPoint(c.v(6));
		auto P_7 = mesh->GetPoint(c.v(7));

		auto X_1 = (P_1 - P_0) + (P_2 - P_3) + (P_5 - P_4) + (P_6 - P_7);
		auto X_2 = (P_3 - P_0) + (P_2 - P_1) + (P_7 - P_4) + (P_6 - P_5);
		auto X_3 = (P_4 - P_0) + (P_5 - P_1) + (P_6 - P_2) + (P_7 - P_3);

		auto X_12 = (P_2 - P_3) - (P_1 - P_0) + (P_6 - P_7) - (P_5 - P_4);
		auto X_13 = (P_5 - P_1) - (P_4 - P_0) + (P_6 - P_2) - (P_7 - P_3);
		auto X_23 = (P_7 - P_4) - (P_3 - P_0) + (P_6 - P_5) - (P_2 - P_1);

		auto T_12 = X_12.Norm() / ((std::min)(X_1.Norm(), X_2.Norm()));
		auto T_13 = X_13.Norm() / ((std::min)(X_1.Norm(), X_3.Norm()));
		auto T_23 = X_23.Norm() / ((std::min)(X_2.Norm(), X_3.Norm()));

		return (std::max)({ T_12, T_13, T_23 });
	}

	// 雅可比, range : [0, MAX], acceptable range [0, MAX], unit cube : 1
	inline float GetCellJacobian(igIndex ch) {
		//be caution about order

		auto c = mesh->GetVolume(ch);
		auto P_0 = mesh->GetPoint(c.v(0));
		auto P_1 = mesh->GetPoint(c.v(1));
		auto P_2 = mesh->GetPoint(c.v(2));
		auto P_3 = mesh->GetPoint(c.v(3));
		auto P_4 = mesh->GetPoint(c.v(4));
		auto P_5 = mesh->GetPoint(c.v(5));
		auto P_6 = mesh->GetPoint(c.v(6));
		auto P_7 = mesh->GetPoint(c.v(7));

		float jacobian = (std::numeric_limits<float>::max)();
		float current_jacobian = 0.0;

		Vector3f L_0, L_2, L_3;

		L_0 = P_1 - P_0;
		L_2 = P_3 - P_0;
		L_3 = P_4 - P_0;
		current_jacobian = DotProduct(CrossProduct(L_2, L_3), L_0);
		if (current_jacobian < jacobian) jacobian = current_jacobian;

		L_0 = P_2 - P_1;
		L_2 = P_0 - P_1;
		L_3 = P_5 - P_1;

		current_jacobian = DotProduct(CrossProduct(L_2, L_3), L_0);
		if (current_jacobian < jacobian) jacobian = current_jacobian;

		L_0 = P_3 - P_2;
		L_2 = P_1 - P_2;
		L_3 = P_6 - P_2;

		current_jacobian = DotProduct(CrossProduct(L_2, L_3), L_0);
		if (current_jacobian < jacobian) jacobian = current_jacobian;

		L_0 = P_0 - P_3;
		L_2 = P_2 - P_3;
		L_3 = P_7 - P_3;

		current_jacobian = DotProduct(CrossProduct(L_2, L_3), L_0);
		if (current_jacobian < jacobian) jacobian = current_jacobian;

		L_0 = P_7 - P_4;
		L_2 = P_5 - P_4;
		L_3 = P_0 - P_4;

		current_jacobian = DotProduct(CrossProduct(L_2, L_3), L_0);
		if (current_jacobian < jacobian) jacobian = current_jacobian;

		L_0 = P_4 - P_5;
		L_2 = P_6 - P_5;
		L_3 = P_1 - P_5;

		current_jacobian = DotProduct(CrossProduct(L_2, L_3), L_0);
		if (current_jacobian < jacobian) jacobian = current_jacobian;

		L_0 = P_5 - P_6;
		L_2 = P_7 - P_6;
		L_3 = P_2 - P_6;

		current_jacobian = DotProduct(CrossProduct(L_2, L_3), L_0);
		if (current_jacobian < jacobian) jacobian = current_jacobian;

		L_0 = P_6 - P_7;
		L_2 = P_4 - P_7;
		L_3 = P_3 - P_7;

		current_jacobian = DotProduct(CrossProduct(L_2, L_3), L_0);
		if (current_jacobian < jacobian) jacobian = current_jacobian;

		return jacobian;
	}

	// 长宽比 , range : [1, MAX], acceptable range [1, MAX], unit cube : 1
	inline float GetCellEdgeRatio(igIndex ch) {
		auto c = mesh->GetVolume(ch);
		auto P_0 = mesh->GetPoint(c.v(0));
		auto P_1 = mesh->GetPoint(c.v(1));
		auto P_2 = mesh->GetPoint(c.v(2));
		auto P_3 = mesh->GetPoint(c.v(3));
		auto P_4 = mesh->GetPoint(c.v(4));
		auto P_5 = mesh->GetPoint(c.v(5));
		auto P_6 = mesh->GetPoint(c.v(6));
		auto P_7 = mesh->GetPoint(c.v(7));

		std::vector<float> lengths(12, 0);
		lengths[0] = (P_1 - P_0).Norm();
		lengths[1] = (P_2 - P_1).Norm();
		lengths[2] = (P_3 - P_2).Norm();
		lengths[3] = (P_3 - P_0).Norm();
		lengths[4] = (P_4 - P_0).Norm();
		lengths[5] = (P_5 - P_1).Norm();
		lengths[6] = (P_6 - P_2).Norm();
		lengths[7] = (P_7 - P_3).Norm();
		lengths[8] = (P_5 - P_4).Norm();
		lengths[9] = (P_6 - P_5).Norm();
		lengths[10] = (P_7 - P_6).Norm();
		lengths[11] = (P_7 - P_4).Norm();

		auto max_ele = std::max_element(lengths.begin(), lengths.end());
		auto min_ele = std::min_element(lengths.begin(), lengths.end());

		return *max_ele / *min_ele;
	}

	// 最大长宽比 , range : [1, MAX], acceptable range [1, 1.3], unit cube : 1
	inline float GetCellMaximinEdgeRatio(igIndex ch) {
		auto c = mesh->GetVolume(ch);
		auto P_0 = mesh->GetPoint(c.v(0));
		auto P_1 = mesh->GetPoint(c.v(1));
		auto P_2 = mesh->GetPoint(c.v(2));
		auto P_3 = mesh->GetPoint(c.v(3));
		auto P_4 = mesh->GetPoint(c.v(4));
		auto P_5 = mesh->GetPoint(c.v(5));
		auto P_6 = mesh->GetPoint(c.v(6));
		auto P_7 = mesh->GetPoint(c.v(7));

		auto X_1 = (P_1 - P_0) + (P_2 - P_3) + (P_5 - P_4) + (P_6 - P_7);
		auto X_2 = (P_3 - P_0) + (P_2 - P_1) + (P_7 - P_4) + (P_6 - P_5);
		auto X_3 = (P_4 - P_0) + (P_5 - P_1) + (P_6 - P_2) + (P_7 - P_3);

		auto L_1 = X_1.Norm();
		auto L_2 = X_2.Norm();
		auto L_3 = X_3.Norm();

		auto A_12 = (std::max)(L_1 / L_2, L_2 / L_1);
		auto A_13 = (std::max)(L_1 / L_3, L_3 / L_1);
		auto A_23 = (std::max)(L_2 / L_3, L_3 / L_2);

		return (std::max)({ A_12, A_13, A_23 });
	}

	// 体积歪斜度/歪斜度 , range : [0, 1], acceptable range [0, 0.5], unit cube : 0
	inline float GetCellSkew(igIndex ch) {
		auto c = mesh->GetVolume(ch);
		auto P_0 = mesh->GetPoint(c.v(0));
		auto P_1 = mesh->GetPoint(c.v(1));
		auto P_2 = mesh->GetPoint(c.v(2));
		auto P_3 = mesh->GetPoint(c.v(3));
		auto P_4 = mesh->GetPoint(c.v(4));
		auto P_5 = mesh->GetPoint(c.v(5));
		auto P_6 = mesh->GetPoint(c.v(6));
		auto P_7 = mesh->GetPoint(c.v(7));

		auto X_1 = (P_1 - P_0) + (P_2 - P_3) + (P_5 - P_4) + (P_6 - P_7);
		auto X_2 = (P_3 - P_0) + (P_2 - P_1) + (P_7 - P_4) + (P_6 - P_5);
		auto X_3 = (P_4 - P_0) + (P_5 - P_1) + (P_6 - P_2) + (P_7 - P_3);

		auto X_1_hat = X_1.Normalized();
		auto X_2_hat = X_2.Normalized();
		auto X_3_hat = X_3.Normalized();

		auto skew_12 = std::abs(DotProduct(X_1_hat, X_2_hat));
		auto skew_13 = std::abs(DotProduct(X_1_hat, X_3_hat));
		auto skew_23 = std::abs(DotProduct(X_2_hat, X_3_hat));

		return (std::max)({ skew_12, skew_13, skew_23 });
	}

	// 伸展度 , range : [0, 1], acceptable range [0.25, 1], unit cube : 1
	inline float GetCellStrech(igIndex ch) {
		auto c = mesh->GetVolume(ch);
		auto P_0 = mesh->GetPoint(c.v(0));
		auto P_1 = mesh->GetPoint(c.v(1));
		auto P_2 = mesh->GetPoint(c.v(2));
		auto P_3 = mesh->GetPoint(c.v(3));
		auto P_4 = mesh->GetPoint(c.v(4));
		auto P_5 = mesh->GetPoint(c.v(5));
		auto P_6 = mesh->GetPoint(c.v(6));
		auto P_7 = mesh->GetPoint(c.v(7));

		std::vector<float> edges(12, 0);
		edges[0] = (P_1 - P_0).Norm();
		edges[1] = (P_2 - P_1).Norm();
		edges[2] = (P_3 - P_2).Norm();
		edges[3] = (P_3 - P_0).Norm();
		edges[4] = (P_4 - P_0).Norm();
		edges[5] = (P_5 - P_1).Norm();
		edges[6] = (P_6 - P_2).Norm();
		edges[7] = (P_7 - P_3).Norm();
		edges[8] = (P_5 - P_4).Norm();
		edges[9] = (P_6 - P_5).Norm();
		edges[10] = (P_7 - P_6).Norm();
		edges[11] = (P_7 - P_4).Norm();

		std::vector<float> diagonals(4, 0);

		diagonals[0] = (P_6 - P_0).Norm();
		diagonals[1] = (P_7 - P_1).Norm();
		diagonals[2] = (P_4 - P_2).Norm();
		diagonals[3] = (P_5 - P_3).Norm();

		float L_min = *(std::min_element(edges.begin(), edges.end()));
		float D_max = *(std::max_element(diagonals.begin(), diagonals.end()));

		return std::sqrt(3.0f) * L_min / D_max;
	}

	// 对角线长度比值, range : [0, 1], acceptable range [0.65, 1], unit cube : 1
	inline float GetCellDiagonal(igIndex ch) {
		auto c = mesh->GetVolume(ch);
		auto P_0 = mesh->GetPoint(c.v(0));
		auto P_1 = mesh->GetPoint(c.v(1));
		auto P_2 = mesh->GetPoint(c.v(2));
		auto P_3 = mesh->GetPoint(c.v(3));
		auto P_4 = mesh->GetPoint(c.v(4));
		auto P_5 = mesh->GetPoint(c.v(5));
		auto P_6 = mesh->GetPoint(c.v(6));
		auto P_7 = mesh->GetPoint(c.v(7));

		std::vector<float> diagonals(4, 0);

		diagonals[0] = (P_6 - P_0).Norm();
		diagonals[1] = (P_7 - P_1).Norm();
		diagonals[2] = (P_4 - P_2).Norm();
		diagonals[3] = (P_5 - P_3).Norm();

		auto max_ele = std::max_element(diagonals.begin(), diagonals.end());
		auto min_ele = std::min_element(diagonals.begin(), diagonals.end());

		return *min_ele / *max_ele;
	}

	// 相对大小平方, range : [0, 1], acceptable range [0, 1], unit cube : 依赖于平均体积
	inline float GetCellRelativeSizeSquared(igIndex ch, float average_volume) {
		auto D = GetCellVolume(ch) / average_volume;
		auto sqr_q = (std::min)(D, 1.0f / D);
		return sqr_q * sqr_q;
	}

private:

	iGameHexMesh* mesh;
};
IGAME_NAMESPACE_END
#endif HexMeshQuality_h
