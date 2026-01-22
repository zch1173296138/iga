/**
 * @class   TetMeshQuality
 * @brief
 */
#ifndef TetMeshQuality_h
#define TetMeshQuality_h


#include "SimpleMeshMath.h"
#include "iGameTetMesh.h"
IGAME_NAMESPACE_BEGIN

class TetMeshQuality :public SimpleMeshMath {
public:

	TetMeshQuality(iGameTetMesh* _mesh) :mesh(_mesh) {}
	~TetMeshQuality() {}

	/*
	* 计算某一个四面体单元的最小/最大长度
	*/
	inline float* GetCellMinAndMaxLen(igIndex ch) {
		auto c = mesh->GetVolume(ch);
		Point v[4];
		for (int i = 0; i < 4; i++) {
			v[i] = mesh->GetPoint(c.v(i));
		}
		float minLength = FLT_MAX, maxLength = 0.0;
		for (int i = 0; i < 4; i++) {
			for (int j = i + 1; j < 4; j++) {
				float length = (v[j] - v[i]).Norm();
				minLength = std::min(length, minLength);
				maxLength = std::max(length, maxLength);
			}
		}
		length[0] = minLength;
		length[1] = maxLength;
		return  length;
	}


	/*
	* 计算某一个四面体单元的边长比 最长边/最短边
	* 正四面体：1
	*/
	inline  float GetCellEdgeRatio(igIndex ch) {
		auto	result = GetCellMinAndMaxLen(ch);
		return  result[1] / result[0];
	}

	/*
	* 计算某一个四面体单元的体积
	*/
	inline float GetCellVolume(igIndex ch) {
		auto c = mesh->GetVolume(ch);
		Point v[4];
		for (int i = 0; i < 4; i++) {
			v[i] = mesh->GetPoint(c.v(i));
		}
		return std::abs(GetTetraVolume(v[0], v[1], v[2], v[3]));
	}


	/*
	* 计算某一个四面体单元的面积 该点对应面的面积
	*/
	inline float* GetCellArea(igIndex ch) {
		auto c = mesh->GetVolume(ch);
		Point v[4];
		for (int i = 0; i < 4; i++) {
			v[i] = mesh->GetPoint(c.v(i));
		}
		areas[0] = GetTriArea(v[1], v[2], v[3]);
		areas[1] = GetTriArea(v[0], v[2], v[3]);
		areas[2] = GetTriArea(v[0], v[1], v[3]);
		areas[3] = GetTriArea(v[0], v[1], v[2]);
		return areas;
	}
	/*
	* 计算某一个四面体单元的内切球的半径  3*volume/sum(area)
	*/
	inline float  GetCellInradius(igIndex ch) {
		auto areas = GetCellArea(ch);
		float volume = GetCellVolume(ch);
		float sumArea = 0;
		for (int i = 0; i < 4; i++) {
			sumArea += areas[i];
		}
		return 3.0 * volume / sumArea;
	}
	/*
	* 计算某一个四面体单元的外接球的球心
	*/
	inline Vector3f GetCellOuterCircle(igIndex ch) {
		auto c = mesh->GetVolume(ch);
		Point v[4];
		for (int i = 0; i < 4; i++) {
			v[i] = mesh->GetPoint(c.v(i));
		}
		return	GetCircumCenterOfTetra(v[0], v[1], v[2], v[3]);
	}
	/*
	* 计算某一个四面体单元的外接球的半径
	*/
	inline float  GetCellCircumradius(igIndex ch) {
		auto c = mesh->GetVolume(ch);
		auto  vertice = mesh->GetPoint(c.v(0));
		auto outcircle = GetCellOuterCircle(ch);
		return (vertice - outcircle).Norm();
	}

	/*
	* 计算某个四面体的纵横比   最长边/( 2*sqrt(6)*内切半径)
	* 接受范围：[1,3]
	* 最好：1
	*/
	inline float GetCellAspectRatio(igIndex ch) {
		float r = GetCellInradius(ch);
		float maxLength = GetCellMinAndMaxLen(ch)[1];

		float  coff = 2.0 * sqrt(6);
		float aspectRatio = maxLength / (coff * r);
		return aspectRatio;
	}


	/*
	* 计算某个四面体的雅可比行列式的结果 为 6倍的体积
	* 接受范围：[0,DBL MAX]
	* 单位长度正四面体：sqrt(2)/2
	*/
	inline float GetCellJacobian(igIndex ch) {
		return GetCellVolume(ch) * 6.0;

	}


	/*
	* 计算某个四面体的某点的塌陷率
	*/
	inline float  GetCellCollapseRatioOfVertex(Vector3f v1, Vector3f v2, Vector3f v3, float volume) {
		float area = CrossProduct((v2 - v1), (v3 - v1)).Norm();
		float high = volume / area * 6;

		float maxLength = std::max((v2 - v1).Norm(), (v3 - v1).Norm());
		maxLength = std::max(maxLength, (float)(v3 - v2).Norm());

		return  high / maxLength;
	}
	/*
	* 计算某个四面体的塌陷率   某点所在高 除以 该点对应的面的最长边。
	* 返回四个点的中最小塌陷率
	* 接受范围：[0.1,DBL MAX]
	* 最好：sqrt(6)/3
	*/
	inline  float  GetCellCollapseRatio(igIndex ch) {
		auto volume = GetCellVolume(ch);
		auto c = mesh->GetVolume(ch);
		Point v[4];
		for (int i = 0; i < 4; i++) {
			v[i] = mesh->GetPoint(c.v(i));
		}
		float CollapseRatio = GetCellCollapseRatioOfVertex(v[1], v[2], v[3], volume);

		CollapseRatio = std::min(CollapseRatio, GetCellCollapseRatioOfVertex(v[0], v[2], v[3], volume));
		CollapseRatio = std::min(CollapseRatio, GetCellCollapseRatioOfVertex(v[1], v[0], v[3], volume));
		CollapseRatio = std::min(CollapseRatio, GetCellCollapseRatioOfVertex(v[1], v[2], v[0], volume));
		return CollapseRatio;

	}


	/*
	*得到某个四面体体积歪斜度 (外接球的正四面体的体积-体积)/外接球的正四面体的体积
	* 接受范围：[0,1]
	* 最好：0
	*/
	inline float GetCellVolSkew(igIndex ch) {
		float circumRadius = GetCellCircumradius(ch);
		float a = circumRadius * 4 / sqrt(6);
		float volume = GetCellVolume(ch);

		float regularVolume = a * a * a * sqrt(2) / 12;
		return (regularVolume - volume) / regularVolume;
	}

	/*
	*得到某个四面体的某一点歪斜度   某个节点到对边中点的线段 与 另外两条边中点连接的线段之间 的较小的角
	*/
	inline float GetCellSkewnessOfVertex(Vector3f v0, Vector3f v1, Vector3f v2) {
		auto m12 = (v1 + v2) / 2;
		auto m01 = (v0 + v1) / 2;
		auto m02 = (v0 + v2) / 2;
		float cosa = DotProduct((v0 - m01).Normalized(), (m01 - m02).Normalized());
		float a = acos(cosa) * 180.0 / M_PI;
		return std::min(a, 180 - a);
	}

	/*
	*得到某个四面体的某个面的歪斜度   为三个点的歪斜度中的最大值  某个节点到对边中点的线段 与 另外两条边中点连接的线段之间 的较小的角
	* 接受范围:(0,90]
	* 最好：90
	*/
	inline float GetCellSkewnessOfFace(igIndex fh) {
		auto f = mesh->GetFace(fh);
		Point v[3];
		for (int i = 0; i < 3; i++) {
			v[i] = mesh->GetPoint(f.v(i));
		}
		float skewOfFace = 0;

		skewOfFace = std::max(GetCellSkewnessOfVertex(v[0], v[1], v[2]), skewOfFace);
		skewOfFace = std::max(GetCellSkewnessOfVertex(v[1], v[0], v[2]), skewOfFace);
		skewOfFace = std::max(GetCellSkewnessOfVertex(v[2], v[1], v[0]), skewOfFace);
		return skewOfFace;
	}

	/*
	*得到某个四面体的歪斜度  为四个面中歪斜度的最大值  某个节点到对边中点的线段 与 另外两条边中点连接的线段之间 的较小的角
	*/
	inline float GetCellSkewness(igIndex ch) {
	}


	/*
	*得到某个四面体的某个面的三个内角
	*/
	inline float* GetCellInternalAnglesOfFace(igIndex fh) {
		auto f = mesh->GetFace(fh);
		iGame::Vector3f v[3];
		for (int i = 0; i < 3; i++) {
			v[i] = mesh->GetPoint(f.v(i));
		}
		angles[0] = GetInternalAnglesOfVertex(v[0], v[1], v[2]);
		angles[1] = GetInternalAnglesOfVertex(v[1], v[0], v[2]);
		angles[2] = GetInternalAnglesOfVertex(v[2], v[1], v[0]);
		return angles;
	}


	/*
	*得到某个四面体的最小内角，角度制
	*/
	inline float GetCellMinInternalAngle(igIndex ch) {
		auto c = mesh->GetVolume(ch);
		float ret = FLT_MAX;
		for (int i = 0; i < 4; i++) {
			auto angles = GetCellInternalAnglesOfFace(c.f(i));
			for (int j = 0; j < 3; j++) {
				ret = std::min(ret, angles[j]);
			}
		}
		return ret;
	}

	/*
	 *得到某个四面体的最大内角，角度制
	 */
	inline float GetCellMaxInternalAngle(igIndex ch) {
		auto c = mesh->GetVolume(ch);
		float ret = -1e9;
		for (int i = 0; i < 4; i++) {
			auto angles = GetCellInternalAnglesOfFace(c.f(i));
			for (int j = 0; j < 3; j++) {
				ret = std::max(ret, angles[j]);
			}
		}
		return ret;
	}


	/*
	* 计算某个四面体的体长宽比   最长边/最短高
	* 单位正四面体：sqrt(3)/2
	*/
	inline float GetCellVolAspectRatio(igIndex ch) {
		float minLength = GetCellMinAndMaxLen(ch)[0];
		float maxLength = GetCellMinAndMaxLen(ch)[1];

		auto c = mesh->GetVolume(ch);
		Point v[4];
		for (int i = 0; i < 4; i++) {
			v[i] = mesh->GetPoint(c.v(i));
		}

		float minHigh = GetHighOfVertex(v[0], v[1], v[2], v[3]);
		minHigh = std::min(GetHighOfVertex(v[1], v[0], v[2], v[3]), minHigh);
		minHigh = std::min(GetHighOfVertex(v[2], v[1], v[0], v[3]), minHigh);
		minHigh = std::min(GetHighOfVertex(v[3], v[1], v[2], v[0]), minHigh);
		return maxLength / minHigh;
	}



	/*
	* 计算所有四面体的等角斜率  max( (Qmax-Qe)/(180-Qe)，(Qe-Qmin)/Qe ) Qmax 最大角 Qmin最小 Qe 60（三角形）或90（四边形） acos(1/3.0)四面体
	* 计算出二面角 求其等角斜率大小
	* 再求所有面中的最大角 和最小角  算出等角斜率
	* 取两者中较大的一个
	*
	* 最好：0
	*
	*/
	inline float GetCellEquiangleSkewness(igIndex ch) {
		auto c = mesh->GetVolume(ch);
		Point v[4];
		for (int i = 0; i < 4; i++) {
			v[i] = mesh->GetPoint(c.v(i));
		}

		Point ab = (v[1] - v[0]).Normalized();
		Point ac = (v[2] - v[0]).Normalized();
		Point ad = (v[3] - v[0]).Normalized();
		Point bc = (v[2] - v[1]).Normalized();
		Point bd = (v[3] - v[1]).Normalized();
		Point cd = (v[3] - v[2]).Normalized();

		Point abc = CrossProduct(bc, ab).Normalized();
		Point abd = CrossProduct(ab, ad).Normalized();
		Point acd = CrossProduct(cd, ad).Normalized();
		Point bcd = CrossProduct(bc, cd).Normalized();

		//二面角
		float alpha = std::acos(-DotProduct(abc, abd));
		float beta = std::acos(-DotProduct(abc, acd));
		float gamma = std::acos(-DotProduct(abc, bcd));
		float delta = std::acos(-DotProduct(abd, acd));
		float epsilon = std::acos(-DotProduct(abd, bcd));
		float zeta = std::acos(-DotProduct(acd, bcd));

		float minAngle = alpha;
		minAngle = std::min(minAngle, beta);
		minAngle = std::min(minAngle, gamma);
		minAngle = std::min(minAngle, delta);
		minAngle = std::min(minAngle, epsilon);
		minAngle = std::min(minAngle, zeta);

		float maxAngle = alpha;
		maxAngle = std::min(maxAngle, beta);
		maxAngle = std::min(maxAngle, gamma);
		maxAngle = std::min(maxAngle, delta);
		maxAngle = std::min(maxAngle, epsilon);
		maxAngle = std::min(maxAngle, zeta);

		float theta = acos(1 / 3.0) * 180.0 / M_PI;
		minAngle *= 180.0 / M_PI;
		maxAngle *= 180.0 / M_PI;

		float dihedralMaxSkew = (maxAngle - theta) / (180.0 - theta);
		float dihedralMinSkew = (theta - minAngle) / theta;

		float maxEquiangleSkew = dihedralMaxSkew;
		maxEquiangleSkew = std::max(maxEquiangleSkew, dihedralMinSkew);

		//面上的内角
		/*float angles[12];

		angles[0] = acos(-(ab * bc));
		angles[1] = acos((bc * ac));
		angles[2] = acos((ac * ab));
		angles[3] = acos(-(ab * bd));
		angles[4] = acos((bd * ad));
		angles[5] = acos((ad * ab));
		angles[6] = acos(-(bc * cd));
		angles[7] = acos((cd * bd));
		angles[8] = acos((bd * bc));
		angles[9] = acos((ad * cd));
		angles[10] = acos(-(cd * ac));
		angles[11] = acos((ac * ad));

			minAngle = angles[0];
			maxAngle = angles[1];
			for (int i = 0; i < 12; i++) {
				minAngle = min(minAngle, angles[i]);
				maxAngle = max(maxAngle, angles[i]);
			}

			minAngle *= 180.0 / TET_PI;
			maxAngle *= 180.0 / TET_PI;*/

		minAngle = GetCellMinInternalAngle(ch);
		maxAngle = GetCellMaxInternalAngle(ch);
		theta = 60.0;
		float maxSkew = (maxAngle - theta) / (180.0 - theta);
		float minSkew = (theta - minAngle) / theta;

		maxEquiangleSkew = std::max(maxEquiangleSkew, maxSkew);
		maxEquiangleSkew = std::max(maxEquiangleSkew, minSkew);
		return 	maxEquiangleSkew;
	}

private:
	iGameTetMesh* mesh;
	float angles[3] = { 0 };
	float areas[4] = { 0 };
	float length[2] = { 0 };
};
IGAME_NAMESPACE_END
#endif TetMeshQuality_h