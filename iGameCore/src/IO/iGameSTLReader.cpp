#include "iGameSTLReader.h"
#include "iGameMath.h"
#include "iGameDataArrayTemplate.h"

#include <fstream>
#include <sstream>
#include <iostream>
#include <cstdint>
#include <cstring>
#include <cmath>
#include <algorithm>
#include <cfloat>
#include <vector>

// ===== Release Debug Macros (works in Release) =====
#ifndef IGAME_RELEASE_DEBUG
	#define IGAME_RELEASE_DEBUG 0   // 你也可以在编译命令里 -DIGAME_RELEASE_DEBUG=1
#endif

#if IGAME_RELEASE_DEBUG
	#include <iostream>
	#include <iomanip>
	#include <type_traits>

	#if defined(_MSC_VER)
	#define IGAME_FUNC_SIG __FUNCSIG__
	#else
	#define IGAME_FUNC_SIG __PRETTY_FUNCTION__
	#endif

	#define IGAME_DBG_PREFIX "[IGDBG] "
	#define IGAME_DBG_LOC " (" << __FILE__ << ":" << __LINE__ << ") "

	#define IGAME_DBG_MSG(msg) \
			do { std::cout << IGAME_DBG_PREFIX << msg << IGAME_DBG_LOC << "\n"; } while(0)

	#define IGAME_DBG_KV(name, value) \
			do { std::cout << IGAME_DBG_PREFIX << (name) << " = " << (value) << IGAME_DBG_LOC << "\n"; } while(0)

	#define IGAME_DBG_HERE() \
			do { std::cout << IGAME_DBG_PREFIX << "HERE: " << IGAME_FUNC_SIG << IGAME_DBG_LOC << "\n"; } while(0)

	// 打印 3D 数组/指针
	#define IGAME_DBG_VEC3(name, v3) \
			do { \
				std::cout << IGAME_DBG_PREFIX << (name) << " = [" \
						  << (v3)[0] << ", " << (v3)[1] << ", " << (v3)[2] << "]" \
						  << IGAME_DBG_LOC << "\n"; \
			} while(0)

	// 打印 iGame::Point（假设可用 v[0]/v[1]/v[2]）
	#define IGAME_DBG_POINT(name, p) \
			do { \
				std::cout << IGAME_DBG_PREFIX << (name) << " = (" \
						  << (p)[0] << ", " << (p)[1] << ", " << (p)[2] << ")" \
						  << IGAME_DBG_LOC << "\n"; \
			} while(0)

	// 打印 vector<Point> 的前 N 个点
	#define IGAME_DBG_POINTS_HEAD(name, vec, N) \
			do { \
				std::cout << IGAME_DBG_PREFIX << (name) << ".size = " << (vec).size() << IGAME_DBG_LOC << "\n"; \
				size_t _n = std::min<size_t>((N), (vec).size()); \
				for (size_t _i = 0; _i < _n; ++_i) { \
					auto& _p = (vec)[_i]; \
					std::cout << IGAME_DBG_PREFIX << (name) << "[" << _i << "] = (" \
							  << _p[0] << ", " << _p[1] << ", " << _p[2] << ")\n"; \
				} \
			} while(0)

	// 打印 faces（vector<...> 每个三角形三个索引）前 N 个
	#define IGAME_DBG_FACES_HEAD(name, vec, N) \
			do { \
				std::cout << IGAME_DBG_PREFIX << (name) << ".size = " << (vec).size() << IGAME_DBG_LOC << "\n"; \
				size_t _n = std::min<size_t>((N), (vec).size()); \
				for (size_t _i = 0; _i < _n; ++_i) { \
					auto& _f = (vec)[_i]; \
					std::cout << IGAME_DBG_PREFIX << (name) << "[" << _i << "] = [" \
							  << _f[0] << ", " << _f[1] << ", " << _f[2] << "]\n"; \
				} \
			} while(0)

#else
// 编译期关闭：零开销
    #define IGAME_DBG_MSG(msg) do {} while(0)
    #define IGAME_DBG_KV(name, value) do {} while(0)
    #define IGAME_DBG_HERE() do {} while(0)
    #define IGAME_DBG_VEC3(name, v3) do {} while(0)
    #define IGAME_DBG_POINT(name, p) do {} while(0)
    #define IGAME_DBG_POINTS_HEAD(name, vec, N) do {} while(0)
    #define IGAME_DBG_FACES_HEAD(name, vec, N) do {} while(0)
#endif
// ===== End Release Debug Macros =====

IGAME_NAMESPACE_BEGIN

	iGameSTLReader::iGameSTLReader() {}
	iGameSTLReader::~iGameSTLReader() {}

	static bool LooksLikeAscii(const std::string& inputFile) {
		std::ifstream fin(inputFile);
		if (!fin) return false;
		char buffer[6] = {0};
		fin.read(buffer, 5);
		if (std::strncmp(buffer, "solid", 5) != 0) return false;
		std::string line;
		std::getline(fin, line);
		for(int i = 0; i < 20 && std::getline(fin, line); ++i) {
			if (line.find("facet") != std::string::npos || line.find("vertex") != std::string::npos) return true;
			for (char c : line) if (static_cast<unsigned char>(c) > 127) return false;
		}
		return true;
	}

	void iGameSTLReader::ReadStlFile(const std::string& inputFile) {
		verts.clear();
		faces.clear();
		std::cout << "[STLReader] Opening file: " << inputFile << std::endl;
		if (LooksLikeAscii(inputFile)) {
			ReadAscii(inputFile);
			if (verts.empty() || faces.empty()) {
				verts.clear(); faces.clear();
				ReadBinary(inputFile);
			}
		} else {
			ReadBinary(inputFile);
		}
		std::cout << "[STLReader] Read finished. Vertices: " << verts.size() << ", Faces: " << faces.size() << std::endl;
	}

	void iGameSTLReader::ReadBinary(const std::string& inputFile) {
		std::ifstream fin(inputFile, std::ios::binary);
		if (!fin) return;
		fin.seekg(0, std::ios::end);
		std::uint64_t fileSize = static_cast<std::uint64_t>(fin.tellg());
		fin.seekg(0, std::ios::beg);
		if (fileSize < 84) return;
		char header[80];
		fin.read(header, 80);
		uint32_t triCountHeader = 0;
		fin.read(reinterpret_cast<char*>(&triCountHeader), 4);
		std::uint64_t dataSize = fileSize - 84;
		uint32_t maxTriCount = static_cast<uint32_t>(dataSize / 50);
		uint32_t finalCount = triCountHeader;
		if (triCountHeader == 0 || triCountHeader > maxTriCount) finalCount = maxTriCount;
		if (finalCount == 0) return;

		std::unordered_map<iGame::Point, size_t> VM;
		verts.reserve(finalCount * 3);
		for (uint32_t i = 0; i < finalCount; ++i) {
			float normal[3]; fin.read(reinterpret_cast<char*>(normal), 12);
			long long vhs[3];
			for (int k = 0; k < 3; ++k) {
				float p[3]; fin.read(reinterpret_cast<char*>(p), 12);
				if (std::isnan(p[0]) || std::isnan(p[1]) || std::isnan(p[2])) { p[0]=0; p[1]=0; p[2]=0; }
				iGame::Point v = { static_cast<double>(p[0]), static_cast<double>(p[1]), static_cast<double>(p[2]) };
				auto it = VM.find(v);
				if (it != VM.end()) vhs[k] = static_cast<long long>(it->second);
				else {
					size_t id = verts.size(); verts.push_back(v); VM[v] = id; vhs[k] = static_cast<long long>(id);
				}
			}
			uint16_t attr = 0; fin.read(reinterpret_cast<char*>(&attr), 2);
			faces.push_back({ vhs[0], vhs[1], vhs[2] });
			if (!fin) break;
		}
	}

	void iGameSTLReader::ReadAscii(const std::string& inputFile) {
		std::ifstream fin(inputFile);
		if (!fin) return;
		std::unordered_map<iGame::Point, size_t> VM;
		std::string line;
		std::vector<long long> tri;
		while (std::getline(fin, line)) {
			if (line.find("vertex") == std::string::npos) continue;
			auto pos = line.find("vertex");
			std::stringstream iss(line.substr(pos + 6));
			double x, y, z;
			if (!(iss >> x >> y >> z)) continue;
			iGame::Point v = { x, y, z };
			size_t id;
			auto it = VM.find(v);
			if (it != VM.end()) id = it->second;
			else { id = verts.size(); verts.push_back(v); VM[v] = id; }
			tri.push_back(static_cast<long long>(id));
			if (tri.size() == 3) { faces.push_back(tri); tri.clear(); }
		}
	}

	void iGameSTLReader::ReadToDataSet(iGameDataSet* dataSet) {
		if (!dataSet) return;
		if (verts.empty()) return;
		IGAME_DBG_HERE();
		IGAME_DBG_KV("dataSet", (void*)dataSet);
		IGAME_DBG_KV("verts.size()", verts.size());
		IGAME_DBG_KV("faces.size()", faces.size());
		IGAME_DBG_POINTS_HEAD("verts(head)", verts, 5);
		IGAME_DBG_FACES_HEAD("faces(head)", faces, 5);

		// 1. 计算原始包围盒
		double minB[3] = {DBL_MAX, DBL_MAX, DBL_MAX};
		double maxB[3] = {-DBL_MAX, -DBL_MAX, -DBL_MAX};
		double center[3] = {0, 0, 0};
		for (const auto& v : verts) {
			if(v[0] < minB[0]) minB[0] = v[0]; if(v[1] < minB[1]) minB[1] = v[1]; if(v[2] < minB[2]) minB[2] = v[2];
			if(v[0] > maxB[0]) maxB[0] = v[0]; if(v[1] > maxB[1]) maxB[1] = v[1]; if(v[2] > maxB[2]) maxB[2] = v[2];
			center[0] += v[0]; center[1] += v[1]; center[2] += v[2];
		}
		center[0] /= verts.size(); center[1] /= verts.size(); center[2] /= verts.size();
		IGAME_DBG_VEC3("minB(raw)", minB);
		IGAME_DBG_VEC3("maxB(raw)", maxB);
		IGAME_DBG_VEC3("center(raw)", center);
		IGAME_DBG_KV("verts.size()", verts.size());

		// 2. 归一化中心
		for (auto& v : verts) { v[0]-=center[0]; v[1]-=center[1]; v[2]-=center[2]; }
		IGAME_DBG_MSG("After center normalization:");
		IGAME_DBG_POINTS_HEAD("verts(norm head)", verts, 5);

		// 3. 自动缩放 & 记录缩放倍数
		double sizeX = maxB[0] - minB[0];
		double sizeY = maxB[1] - minB[1];
		double sizeZ = maxB[2] - minB[2];
		double maxDim = std::max({sizeX, sizeY, sizeZ});
		double scaleFactor = 1.0; // 默认倍数

		if (maxDim > 0.0 && maxDim < 1.0) {
			scaleFactor = 10.0 / maxDim;
			std::cout << "[STLReader] Auto-Scaling triggered! Factor: " << scaleFactor << std::endl;
			for (auto& v : verts) { v[0]*=scaleFactor; v[1]*=scaleFactor; v[2]*=scaleFactor; }
		}

		// 4. 将缩放倍数和归一化中心存入 DataSet (作为 PointData 中的一个特殊标量数组)
		// 这样后续的 QuadDominantGenerator 就能读取这个值了
		if (!dataSet->GetPointData()) {
			dataSet->SetPointData(iGamePointData::New());
		}
		iGameFloatArray* scaleArray = iGameFloatArray::New();
		scaleArray->SetName("IGAME_SCALE_FACTOR"); // 特殊标识符
		scaleArray->SetNumberOfValues(1);
		scaleArray->SetValue(0, static_cast<float>(scaleFactor));
		dataSet->GetPointData()->AddScalars(scaleArray);

		iGameFloatArray* centerArray = iGameFloatArray::New();
		centerArray->SetName("IGAME_STL_CENTER"); // 特殊标识符
		centerArray->SetNumberOfComponents(3);         // 每个tuple三个分量(x,y,z)
		centerArray->SetNumberOfTuples(1);             // 只存一个中心
		centerArray->SetValue(0, static_cast<float>(center[0])); // x
		centerArray->SetValue(1, static_cast<float>(center[1])); // y
		centerArray->SetValue(2, static_cast<float>(center[2])); // z
		dataSet->GetPointData()->AddVectors(centerArray);

		// 5. 设置点和面
		iGamePoints* Points = iGamePoints::New();
		for (const auto& v : verts) { double p[3] = { v[0], v[1], v[2] }; Points->AddPoint(p); }
		dataSet->SetPoints(Points);

		iGameCellArray<iGameTriangle>* Triangles = iGameCellArray<iGameTriangle>::New();
		for (const auto& f : faces) { igIndex vhs[3] = { (igIndex)f[0], (igIndex)f[1], (igIndex)f[2] }; Triangles->AddCell(vhs, 3); }
		dataSet->SetTriangles(Triangles);
		IGAME_DBG_MSG("Points and Triangles have been set to DataSet.");
		IGAME_DBG_KV("Points ptr", (void*)Points);
		IGAME_DBG_KV("Triangles ptr", (void*)Triangles);



		dataSet->GenTypedMesh();
		dataSet->ComputeBounds();
	}

IGAME_NAMESPACE_END