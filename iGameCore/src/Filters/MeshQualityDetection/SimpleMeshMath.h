/**
 * @class   SimpleMeshMath
 * @brief
 */
 //simle mesh math algorithm,the parameter of function is Vector3f(Point)
#ifndef SimpleMeshMath_h
#define SimpleMeshMath_h

#include "iGameVectorD.h"
#include "iGameObject.h"
#include <math.h>
IGAME_NAMESPACE_BEGIN
class SimpleMeshMath {
public:
	//计算∠012的大小
	static float GetInternalAnglesOfVertex(Vector3f& v0, Vector3f& v1, Vector3f& v2) {
		auto e1 = (v0 - v1).Normalized();
		auto e2 = (v2 - v1).Normalized();
		auto ret = std::acos(DotProduct(e1, e2)) * 180.0 / M_PI;
		return  ret;;
	}
	//计算四面体0123的大小,注意这里结果可以为负数
	static float GetTetraVolume(Vector3f v0, Vector3f v1, Vector3f v2, Vector3f v3) {
		auto n = CrossProduct(v1 - v0, v2 - v0).Normalized();
		float area = CrossProduct(v1 - v0, v2 - v0).Norm() * 0.5;
		float height = DotProduct(n, v3 - v0);
		//这里体积可以为负
		return area * height / 3;
	}
	//三角形012的面积
	static float GetTriArea(Vector3f v0, Vector3f v1, Vector3f v2) {
		return  CrossProduct(v1 - v0, v2 - v0).Norm() * 0.5;
	}
	//由v0,v1,v2组成平面的法向量
	static Vector3f GetTriNormal(Vector3f v0, Vector3f v1, Vector3f v2) {
		return  CrossProduct(v1 - v0, v2 - v0).Normalized();
	}
	//点v0到由v0,v1,v2组成平面的距离（高度）
	inline static float GetHighOfVertex(Vector3f v0, Vector3f v1, Vector3f v2, Vector3f v3) {
		auto  normOfFace = GetTriNormal(v1, v2, v3);
		return std::abs(DotProduct(normOfFace, v0 - v1));
	}
	//由v0,v1,v2组成三角形的外心
	inline  static Vector3f GetCircumCenterOfTriangle(Vector3f v0, Vector3f v1, Vector3f v2) {
		float x1 = v0[0], y1 = v0[1], z1 = v0[2];
		float x2 = v1[0], y2 = v1[1], z2 = v1[2];
		float x3 = v2[0], y3 = v2[1], z3 = v2[2];

		float	a1 = y1 * z2 - y2 * z1 - y1 * z3 + y3 * z1 + y2 * z3 - y3 * z2;
		float	b1 = -(x1 * z2 - x2 * z1 - x1 * z3 + x3 * z1 + x2 * z3 - x3 * z2);
		float	c1 = x1 * y2 - x2 * y1 - x1 * y3 + x3 * y1 + x2 * y3 - x3 * y2;
		float	d1 = -(x1 * y2 * z3 - x1 * y3 * z2 - x2 * y1 * z3 + x2 * y3 * z1 + x3 * y1 * z2 - x3 * y2 * z1);
		float	a2 = 2 * (x2 - x1);
		float	b2 = 2 * (y2 - y1);
		float	c2 = 2 * (z2 - z1);
		float	d2 = x1 * x1 + y1 * y1 + z1 * z1 - x2 * x2 - y2 * y2 - z2 * z2;
		float	a3 = 2 * (x3 - x1);
		float	b3 = 2 * (y3 - y1);
		float	c3 = 2 * (z3 - z1);
		float	d3 = x1 * x1 + y1 * y1 + z1 * z1 - x3 * x3 - y3 * y3 - z3 * z3;

		float	x = -(b1 * c2 * d3 - b1 * c3 * d2 - b2 * c1 * d3 + b2 * c3 * d1 + b3 * c1 * d2 - b3 * c2 * d1) / (a1 * b2 * c3 - a1 * b3 * c2 - a2 * b1 * c3 + a2 * b3 * c1 + a3 * b1 * c2 - a3 * b2 * c1);
		float	y = (a1 * c2 * d3 - a1 * c3 * d2 - a2 * c1 * d3 + a2 * c3 * d1 + a3 * c1 * d2 - a3 * c2 * d1) / (a1 * b2 * c3 - a1 * b3 * c2 - a2 * b1 * c3 + a2 * b3 * c1 + a3 * b1 * c2 - a3 * b2 * c1);
		float	z = -(a1 * b2 * d3 - a1 * b3 * d2 - a2 * b1 * d3 + a2 * b3 * d1 + a3 * b1 * d2 - a3 * b2 * d1) / (a1 * b2 * c3 - a1 * b3 * c2 - a2 * b1 * c3 + a2 * b3 * c1 + a3 * b1 * c2 - a3 * b2 * c1);

		return { x,y,z };
	//下面的方法由于有sqrt可能导致精度不够
	/*	Vector3f e12 = v1 - v0;
		Vector3f e23 = v2 - v1;
		double a = e12.Norm();
		double b = e23.Norm();
		double c = (v0 - v2).Norm();
		double p = (a + b + c) / 2;
		double s = sqrt(p * (p - a) * (p - b) * (p - c));
		double r = a * b * c / (4 * s);
		std::cout << a << ' ' << r << std::endl;
		Vector3f E = (v0 + v1) / 2;
		Vector3f EF_N = ((e12.Cross(e23)).Cross(e12)).Normalized();
		float EF_len = r * r - a * a / 4.0;

		std::cout << EF_len << std::endl;
		EF_len = sqrt(abs(EF_len));
		Vector3f EF = EF_len * EF_N;
		Vector3f F1 = E + EF;
		Vector3f F2 = E - EF;
		return std::abs(r * r - (v2 - F1).SquaredNorm()) < std::abs(r * r - (v2 - F2).SquaredNorm()) ? F1 : F2;*/

	}

	//由v0,v1,v2,v3组成四面体的外接球球心
	inline static Vector3f GetCircumCenterOfTetra(Vector3f v0, Vector3f v1, Vector3f v2, Vector3f v3) {


		float a = v0[0] - v1[0], b = v0[1] - v1[1], c = v0[2] - v1[2];
		float a1 = v2[0] - v3[0], b1 = v2[1] - v3[1], c1 = v2[2] - v3[2];
		float a2 = v1[0] - v2[0], b2 = v1[1] - v2[1], c2 = v1[2] - v2[2];
		float A = v0[0] * v0[0] - v1[0] * v1[0];
		float B = v0[1] * v0[1] - v1[1] * v1[1];
		float C = v0[2] * v0[2] - v1[2] * v1[2];
		float A1 = v2[0] * v2[0] - v3[0] * v3[0];
		float B1 = v2[1] * v2[1] - v3[1] * v3[1];
		float C1 = v2[2] * v2[2] - v3[2] * v3[2];
		float A2 = v1[0] * v1[0] - v2[0] * v2[0];
		float B2 = v1[1] * v1[1] - v2[1] * v2[1];
		float C2 = v1[2] * v1[2] - v2[2] * v2[2];
		float P = (A + B + C) / 2;
		float Q = (A1 + B1 + C1) / 2;
		float R = (A2 + B2 + C2) / 2;

		// D是系数行列式，利用克拉默法则
		float D = a * b1 * c2 + a2 * b * c1 + c * a1 * b2 - (a2 * b1 * c + a1 * b * c2 + a * b2 * c1);
		float Dx = P * b1 * c2 + b * c1 * R + c * Q * b2 - (c * b1 * R + P * c1 * b2 + Q * b * c2);
		float Dy = a * Q * c2 + P * c1 * a2 + c * a1 * R - (c * Q * a2 + a * c1 * R + c2 * P * a1);
		float Dz = a * b1 * R + b * Q * a2 + P * a1 * b2 - (a2 * b1 * P + a * Q * b2 + R * b * a1);
		if (D == 0) {
			std::cout << " four points in same palne\n";
			return { 0,0,0 };
		}
		else {
			return { Dx / D ,Dy / D ,Dz / D };
		}
	}

};
IGAME_NAMESPACE_END
#endif SimpleMeshMath_h