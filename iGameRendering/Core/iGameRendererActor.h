/**
* @file
* @brief    Represents an object (geometry & properties) in a rendered scene.
* @details  iGameRendering module.
* @author   m_ky
* @date     4/26/2024
* @version  v1.0.0
* @par Copyright(c): Hangzhou Dianzi University iGame Laboratory
* @par History:
*    v1.0.0: m_ky, 4/26/2024, first create this file\n
*/

#ifndef OPENIGAME_IGAMERENDERERACTOR_H
#define OPENIGAME_IGAMERENDERERACTOR_H

#include "iGameRendererCommon.h"
#include "iGameRendererOctree.h"
#include <unordered_map>

namespace iGameRenderer
{

	class Actor : protected QOpenGLFunctions_4_5_Core {
	private:
		struct PointObject {
			DataType dataType = DataType::POSITION_NULL;
			QOpenGLVertexArrayObject VAO;
			QOpenGLBuffer positionVBO{ QOpenGLBuffer::VertexBuffer };
			QOpenGLBuffer colorVBO{ QOpenGLBuffer::VertexBuffer };
			uint32_t positionSize = 0;
			QOpenGLBuffer positionEBO{ QOpenGLBuffer::IndexBuffer };
			uint32_t indexSize = 0;

			PointObject() = default;
			void create();
			void destroy();
		};
		struct LineObject {
			DataType dataType = DataType::POSITION_NULL;
			QOpenGLVertexArrayObject VAO;
			QOpenGLBuffer positionVBO{ QOpenGLBuffer::VertexBuffer };
			QOpenGLBuffer colorVBO{ QOpenGLBuffer::VertexBuffer };
			uint32_t positionSize = 0;
			QOpenGLBuffer positionEBO{ QOpenGLBuffer::IndexBuffer };
			uint32_t indexSize = 0;

			LineObject() = default;
			void create();
			void destroy();
		};
		struct TriangleObject {
			DataType dataType = DataType::POSITION_NULL;
			QOpenGLVertexArrayObject VAO;
			QOpenGLBuffer positionVBO{ QOpenGLBuffer::VertexBuffer };
			QOpenGLBuffer colorVBO{ QOpenGLBuffer::VertexBuffer };
			QOpenGLBuffer normalVBO{ QOpenGLBuffer::VertexBuffer };
			QOpenGLBuffer textureVBO{ QOpenGLBuffer::VertexBuffer };
			uint32_t positionSize = 0;
			QOpenGLBuffer positionEBO{ QOpenGLBuffer::IndexBuffer };
			uint32_t indexSize = 0;

			// quad
			DataType quadDataType = DataType::POSITION_NULL;
			QOpenGLVertexArrayObject quadVAO;
			QOpenGLBuffer quadPositionEBO{ QOpenGLBuffer::IndexBuffer };
			uint32_t quadIndexSize = 0;

			TriangleObject() = default;
			void create();
			void destroy();
		};

	public:
		Actor();
		explicit Actor(bool visibility);
		~Actor();

		void drawPoints();
		void draw(LineObject*);
		void drawLines();
		void draw(TriangleObject*);
		void drawTriangles();

		void updateRenderPointData(const PointInputStateInfo& inputPointInfo);
		void updateRenderLineData(const LineInputStateInfo& inputLineInfo);
		void updateRenderFaceData(const TriangleInputStateInfo& inputTriangleInfo);
		int addPointObject(const PointInputStateInfo& pointInputInfo);
		int addLineObject(const LineInputStateInfo& lineInputInfo);
		int addTriangleObject(const TriangleInputStateInfo& triangleInputInfo);
		bool removePointObject(int pointObjectIndex);
		bool removeLineObject(int lineObjectIndex);
		bool removeTriangleObject(int triangleObjectIndex);

		void setDrawStatus(bool shouldDraw, bool drawColor = false,
			bool drawTexture = false);
		void setDrawMode(uint32_t drawMode);
		void setVisibility(bool visibility);
		void setUseColor(bool useColor);
		void setRenderData(const VertexInputStateInfo& vertexInputInfo);
		[[nodiscard]] inline bool getDrawColor() const { return this->drawColor; };
		[[nodiscard]] inline uint32_t getDrawMode() const { return this->drawMode; }
		[[nodiscard]] inline bool getVisibility() const { return this->visibility; }
		[[nodiscard]] inline igm::vec3 getActorCenter() const {
			return this->center;
		}
		[[nodiscard]] inline float getActorRadius() const { return this->radius; }

		void setUniformColorLocation(GLint colorLocation);

		void occlusionCulling();

	private:
		// Helper function to allocate VBO data if the pointer is not null
		static void allocateVBO(QOpenGLBuffer& vbo, const void* data, int size);
		// Helper function to set vertex attribute
		static void setVertexAttrib(GLuint index, int size, GLenum type,
			GLboolean normalized, GLsizei stride,
			const void* pointer);
		static void setPointData(PointObject* pointObject,
			const PointInputStateInfo& pointInputInfo);
		static void setLineData(LineObject* lineObject,
			const LineInputStateInfo& lineInputInfo);
		static void
			setTriangleData(TriangleObject* triangleObject,
				const TriangleInputStateInfo& triangleInputInfo);

	private:
		// octree node
		bool isAccelerate = false;
		uint32_t accelerationSizeBound =
			1 << 31; // Compare with positionSize(Triangle / 3)
		std::vector<iGameRendererOctreeNode*> visibleNodes;
		std::vector<iGameRendererOctreeNode*> invisibleNodes;

		// origin data
		PointObject rawPoint;
		LineObject rawLine;
		TriangleObject rawTriangle;

		// additional data
		std::unordered_map<int, PointObject*> addiPoint;
		std::unordered_map<int, LineObject*> addiLine;
		std::unordered_map<int, TriangleObject*> addiTriangle;
		int nextPointID = 0;
		int nextLineID = 0;
		int nextTriangleID = 0;

		std::unique_ptr<iGameRendererOctree> octree = nullptr;
		igm::vec3 center = igm::vec3(0.0f);
		float radius = 1.0f;
		uint32_t drawMode = DrawMode::DRAW_TRIANGLE |
			DrawMode::DRAW_LINE; ///< Draw mode of the actor.
		bool visibility = true;   ///< Visibility status of the actor.
		bool drawColor = false;   ///< Whether to draw with color.
		bool drawTexture = false; ///< Whether to draw with texture.

		GLint colorLocation;
	};

} // namespace iGameRenderer

#endif // OPENIGAME_IGAMERENDERERACTOR_H
