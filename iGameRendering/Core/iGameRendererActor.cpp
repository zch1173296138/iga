//
// Created by m_ky on 2024/4/26.
//

#include "iGameRendererActor.h"

namespace iGameRenderer
{
void Actor::PointObject::create() {
    VAO.create();
    positionVBO.create();
    colorVBO.create();
    positionEBO.create();
}
void Actor::LineObject::create() {
    VAO.create();
    positionVBO.create();
    colorVBO.create();
    positionEBO.create();
}
void Actor::TriangleObject::create() {
    VAO.create();
    positionVBO.create();
    colorVBO.create();
    normalVBO.create();
    textureVBO.create();
    positionEBO.create();
    quadVAO.create();
    quadPositionEBO.create();
}
void Actor::PointObject::destroy() {
    VAO.destroy();
    positionVBO.destroy();
    colorVBO.destroy();
    positionEBO.destroy();
}
void Actor::LineObject::destroy() {
    VAO.destroy();
    positionVBO.destroy();
    colorVBO.destroy();
    positionEBO.destroy();
}
void Actor::TriangleObject::destroy() {
    VAO.destroy();
    positionVBO.destroy();
    colorVBO.destroy();
    normalVBO.destroy();
    textureVBO.destroy();
    positionEBO.destroy();
    quadVAO.destroy();
    quadPositionEBO.destroy();
}

Actor::Actor() {
    initializeOpenGLFunctions();
    rawPoint.create();
    rawLine.create();
    rawTriangle.create();
}

Actor::Actor(bool _visibility) : visibility(_visibility) {
    initializeOpenGLFunctions();
    rawPoint.create();
    rawLine.create();
    rawTriangle.create();
}

Actor::~Actor() {
    rawPoint.destroy();
    rawLine.destroy();
    rawTriangle.destroy();
}

void Actor::setDrawStatus(bool _shouldDraw, bool _drawColor,
                          bool _drawTexture) {
    visibility = _shouldDraw, drawColor = _drawColor,
    drawTexture = _drawTexture;
}

void Actor::setDrawMode(uint32_t _drawMode) { drawMode = _drawMode; }

void Actor::setVisibility(bool _visibility) { visibility = _visibility; }

void Actor::setUseColor(bool useColor) { this->drawColor = useColor; }

void Actor::setRenderData(const VertexInputStateInfo& vertexInputInfo) {
    // have no data i20nput
    if (!vertexInputInfo.pointInfo.has_value() &&
        !vertexInputInfo.lineInfo.has_value() &&
        !vertexInputInfo.triangleInfo.has_value()) {
        return;
    }

    if (vertexInputInfo.triangleInfo.has_value() &&
        vertexInputInfo.triangleInfo.value().positionSize >
                accelerationSizeBound) {
        isAccelerate = true;
        // get bounding-box and build octree
        this->octree = std::make_unique<iGameRendererOctree>(
                vertexInputInfo.triangleInfo.value());
        visibleNodes = this->octree->getLeafNodes();
        this->center = octree->getRoot()->center;
        this->radius = octree->getRoot()->radius;
    } else {
        // get bounding-box
        igm::vec3 min(FLT_MAX);
        igm::vec3 max(-FLT_MAX);
        if (vertexInputInfo.pointInfo.has_value() &&
            vertexInputInfo.pointInfo.value().dataType !=
                    DataType::POSITION_NULL) {
            const auto& pointInfo = vertexInputInfo.pointInfo.value();
            // update VBO and EBO buffer
            setPointData(&rawPoint, pointInfo);
            for (int i = 0; i < pointInfo.positionSize / 3; i++) {
                igm::vec3 point = {pointInfo.positions[i * 3 + 0],
                                   pointInfo.positions[i * 3 + 1],
                                   pointInfo.positions[i * 3 + 2]};
                min = igm::min(min, point);
                max = igm::max(max, point);
            }
        } else if (vertexInputInfo.triangleInfo.has_value() &&
                   (vertexInputInfo.triangleInfo.value().dataType !=
                            DataType::POSITION_NULL ||
                    vertexInputInfo.triangleInfo.value().quadDataType !=
                            DataType::POSITION_NULL)) {
            PointInputStateInfo info{};

            info.dataType = DataType ::POSITION_ARRAY;
            info.colors = vertexInputInfo.triangleInfo->colors;
            info.positions = vertexInputInfo.triangleInfo->positions;
            info.positionSize = vertexInputInfo.triangleInfo->positionSize;
            setPointData(&rawPoint, info);
        }
        if (vertexInputInfo.lineInfo.has_value() &&
            vertexInputInfo.lineInfo.value().dataType !=
                    DataType::POSITION_NULL) {
            const auto& lineInfo = vertexInputInfo.lineInfo.value();
            // update VBO and EBO buffer
            setLineData(&rawLine, lineInfo);
            //for (int i = 0; i < lineInfo.positionSize / 3; i++) {
            //    igm::vec3 point = {lineInfo.positions[i * 3 + 0],
            //                       lineInfo.positions[i * 3 + 1],
            //                       lineInfo.positions[i * 3 + 2]};
            //    min = igm::min(min, point);
            //    max = igm::max(max, point);
            //}
        }
        if (vertexInputInfo.triangleInfo.has_value() &&
            (vertexInputInfo.triangleInfo.value().dataType !=
                     DataType::POSITION_NULL ||
             vertexInputInfo.triangleInfo.value().quadDataType !=
                     DataType::POSITION_NULL)) {
            const auto& triangleInfo = vertexInputInfo.triangleInfo.value();
            // update VBO and EBO buffer
            setTriangleData(&rawTriangle, triangleInfo);

            for (int i = 0; i < triangleInfo.positionSize / 3; i++) {
                igm::vec3 point = {triangleInfo.positions[i * 3 + 0],
                                   triangleInfo.positions[i * 3 + 1],
                                   triangleInfo.positions[i * 3 + 2]};
                min = igm::min(min, point);
                max = igm::max(max, point);
            }
        }
        this->center = (min + max) / 2;
        this->radius = (max - min).length() / 2;
    }
}


void Actor::drawPoints() {
    static const auto draw = [this](PointObject* pointObject) {
        pointObject->VAO.bind();
        switch (pointObject->dataType) {
            case DataType::POSITION_NULL:
                break;
            case DataType::POSITION_ARRAY:
                glDrawArrays(GL_POINTS, 0, pointObject->positionSize / 3);
                break;
            case DataType::POSITION_ELEMENT:
                glDrawElements(GL_POINTS, pointObject->indexSize,
                               GL_UNSIGNED_INT, 0);
                break;
        }
        pointObject->VAO.release();
    };

    // draw raw data
    draw(&rawPoint);

    // draw additional data
    for (const auto& pair: addiPoint) {
        PointObject* pointObject = pair.second;
        draw(pointObject);
    }
}
void Actor::draw(LineObject* lineObject)
{
    lineObject->VAO.bind();
    switch (lineObject->dataType) {
    case DataType::POSITION_NULL:
        break;
    case DataType::POSITION_ARRAY:
        glDrawArrays(GL_LINES, 0, lineObject->positionSize / 3);
        break;
    case DataType::POSITION_ELEMENT:
        glDrawElements(GL_LINES, lineObject->indexSize, GL_UNSIGNED_INT,
            0);
        break;
    }
    lineObject->VAO.release();
}
void Actor::drawLines() {


    // draw raw data
    draw(&rawLine);

    // draw additional data
    for (const auto& pair: addiLine) {
        LineObject* lineObject = pair.second;
        draw(lineObject);
    }
}
void Actor::draw(TriangleObject* triangleObject)
{
    triangleObject->VAO.bind();
    switch (triangleObject->dataType) {
    case DataType::POSITION_NULL:
        break;
    case DataType::POSITION_ARRAY:
        glDrawArrays(GL_TRIANGLES, 0,
            triangleObject->positionSize / 3);
        break;
    case DataType::POSITION_ELEMENT:
        glDrawElements(GL_TRIANGLES, triangleObject->indexSize,
            GL_UNSIGNED_INT, 0);
        break;
    }
    triangleObject->VAO.release();

    // quad
    triangleObject->quadVAO.bind();
    switch (triangleObject->quadDataType) {
    case DataType::POSITION_NULL:
        break;
    case DataType::POSITION_ARRAY:
        glDrawArrays(GL_QUADS, 0, triangleObject->positionSize / 3);
        break;
    case DataType::POSITION_ELEMENT:
        glDrawElements(GL_QUADS, triangleObject->quadIndexSize,
            GL_UNSIGNED_INT, 0);
        break;
    }
    triangleObject->quadVAO.release();
};
void Actor::drawTriangles() {
    if (isAccelerate) {
        // render visible nodes
        glDepthMask(GL_TRUE);
        glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
        for (auto node: visibleNodes) { node->drawTriangles(); }

        // conditional rendering invisible nodes
        glDepthMask(GL_FALSE);
        glColorMask(GL_FALSE, GL_FALSE, GL_FALSE, GL_FALSE);
        for (auto node: invisibleNodes) {
            glBeginQuery(GL_SAMPLES_PASSED, node->occlusionQuery);
            node->drawBox();
            glEndQuery(GL_SAMPLES_PASSED);
        }
        glDepthMask(GL_TRUE);
        glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
        for (auto node: invisibleNodes) {
            glBeginConditionalRender(node->occlusionQuery, GL_QUERY_NO_WAIT);
            node->drawTriangles();
            glEndConditionalRender();
        }

        std::cout << std::format("[  Debug] visible:{}, invisible:{}.\n",
                                 visibleNodes.size(), invisibleNodes.size());
    } else {
 
        // draw raw data
        draw(&rawTriangle);

        // draw additional data
        for (const auto& pair: addiTriangle) {
            TriangleObject* triangleObject = pair.second;
            draw(triangleObject);
        }
    }
}
void Actor::updateRenderPointData(const PointInputStateInfo& inputPointInfo) {
    // update point data
    rawPoint.VAO.bind();
    if (inputPointInfo.dataType != rawPoint.dataType) {
        rawPoint.dataType = inputPointInfo.dataType;
    }
    if (inputPointInfo.positionSize != rawPoint.positionSize) {
        rawPoint.positionSize = inputPointInfo.positionSize;
    }
    if (inputPointInfo.positions != nullptr) {
        allocateVBO(rawPoint.positionVBO, inputPointInfo.positions,
                    rawPoint.positionSize * sizeof(float));
        rawPoint.positionVBO.bind();
        setVertexAttrib(0, 3, GL_FLOAT, GL_FALSE, 0, (void*) 0);
    }
    if (inputPointInfo.colors != nullptr) {
        allocateVBO(rawPoint.colorVBO, inputPointInfo.colors,
                    rawPoint.positionSize * sizeof(float));
        rawPoint.colorVBO.bind();
        setVertexAttrib(1, 3, GL_FLOAT, GL_FALSE, 0, (void*) 0);
    }
    if (inputPointInfo.indexSize != rawPoint.indexSize) {
        rawPoint.indexSize = inputPointInfo.indexSize;
    }
    if (inputPointInfo.indices != nullptr) {
        allocateVBO(rawPoint.positionEBO, inputPointInfo.indices,
                    rawPoint.indexSize * sizeof(uint32_t));
    }
    rawPoint.VAO.release();
}

void Actor::updateRenderLineData(const LineInputStateInfo& inputLineInfo) {
    // update line data
    rawLine.VAO.bind();
    if (inputLineInfo.dataType != rawLine.dataType) {
        rawLine.dataType = inputLineInfo.dataType;
    }
    if (inputLineInfo.positionSize != rawLine.positionSize) {
        rawLine.positionSize = inputLineInfo.positionSize;
    }
    if (inputLineInfo.positions != nullptr) {
        allocateVBO(rawLine.positionVBO, inputLineInfo.positions,
                    rawLine.positionSize * sizeof(float));
        rawLine.positionVBO.bind();
        setVertexAttrib(0, 3, GL_FLOAT, GL_FALSE, 0, (void*) 0);
    }
    if (inputLineInfo.colors != nullptr) {
        allocateVBO(rawLine.colorVBO, inputLineInfo.colors,
                    rawLine.positionSize * sizeof(float));
        rawLine.colorVBO.bind();
        setVertexAttrib(1, 3, GL_FLOAT, GL_FALSE, 0, (void*) 0);
    }
    if (inputLineInfo.indexSize != rawLine.indexSize) {
        rawLine.indexSize = inputLineInfo.indexSize;
    }
    if (inputLineInfo.indices != nullptr) {
        allocateVBO(rawLine.positionEBO, inputLineInfo.indices,
                    rawLine.indexSize * sizeof(uint32_t));
    }
    rawLine.VAO.release();
}

void Actor::updateRenderFaceData(
        const TriangleInputStateInfo& inputTriangleInfo) {
    //  update triangle and quad data
    rawTriangle.VAO.bind();
    if (inputTriangleInfo.dataType != rawTriangle.dataType) {
        rawTriangle.dataType = inputTriangleInfo.dataType;
    }
    if (inputTriangleInfo.positionSize != rawTriangle.positionSize) {
        rawTriangle.positionSize = inputTriangleInfo.positionSize;
    }
    if (inputTriangleInfo.positions != nullptr) {
        allocateVBO(rawTriangle.positionVBO, inputTriangleInfo.positions,
                    rawTriangle.positionSize * sizeof(float));
        rawTriangle.positionVBO.bind();
        setVertexAttrib(0, 3, GL_FLOAT, GL_FALSE, 0, (void*) 0);
    }
    if (inputTriangleInfo.colors != nullptr) {
        allocateVBO(rawTriangle.colorVBO, inputTriangleInfo.colors,
                    rawTriangle.positionSize * sizeof(float));
        rawTriangle.colorVBO.bind();
        setVertexAttrib(1, 3, GL_FLOAT, GL_FALSE, 0, (void*) 0);
    }
    if (inputTriangleInfo.normals != nullptr) {
        allocateVBO(rawTriangle.normalVBO, inputTriangleInfo.normals,
                    rawTriangle.positionSize * sizeof(float));
        rawTriangle.normalVBO.bind();
        setVertexAttrib(2, 3, GL_FLOAT, GL_FALSE, 0, (void*) 0);
    }
    if (inputTriangleInfo.textures != nullptr) {
        allocateVBO(rawTriangle.textureVBO, inputTriangleInfo.textures,
                    rawTriangle.positionSize * sizeof(float));
        rawTriangle.textureVBO.bind();
        setVertexAttrib(3, 2, GL_FLOAT, GL_FALSE, 0, (void*) 0);
    }
    if (inputTriangleInfo.indexSize != rawTriangle.indexSize) {
        rawTriangle.indexSize = inputTriangleInfo.indexSize;
    }
    if (inputTriangleInfo.indices != nullptr) {
        allocateVBO(rawTriangle.positionEBO, inputTriangleInfo.indices,
                    rawTriangle.indexSize * sizeof(uint32_t));
    }
    rawTriangle.VAO.release();

    rawTriangle.quadVAO.bind();
    if (inputTriangleInfo.positions != nullptr) {
        rawTriangle.positionVBO.bind();
        setVertexAttrib(0, 3, GL_FLOAT, GL_FALSE, 0, (void*) 0);
    }
    if (inputTriangleInfo.colors != nullptr) {
        rawTriangle.colorVBO.bind();
        setVertexAttrib(1, 3, GL_FLOAT, GL_FALSE, 0, (void*) 0);
    }
    if (inputTriangleInfo.normals != nullptr) {
        rawTriangle.normalVBO.bind();
        setVertexAttrib(2, 3, GL_FLOAT, GL_FALSE, 0, (void*) 0);
    }
    if (inputTriangleInfo.textures != nullptr) {
        rawTriangle.textureVBO.bind();
        setVertexAttrib(3, 2, GL_FLOAT, GL_FALSE, 0, (void*) 0);
    }
    if (inputTriangleInfo.quadIndices != nullptr &&
        inputTriangleInfo.quadIndexSize != rawTriangle.quadIndexSize) {
        rawTriangle.quadIndexSize = inputTriangleInfo.quadIndexSize;
        rawTriangle.quadPositionEBO.bind();
        allocateVBO(rawTriangle.quadPositionEBO, inputTriangleInfo.quadIndices,
                    rawTriangle.quadIndexSize * sizeof(uint32_t));
    }
    rawTriangle.quadVAO.release();
}

void Actor::allocateVBO(QOpenGLBuffer& vbo, const void* data, int size) {
    if (data != nullptr) {
        vbo.bind();
        vbo.allocate(data, size);
    }
}

void Actor::setVertexAttrib(GLuint index, int size, GLenum type,
                            GLboolean normalized, GLsizei stride,
                            const void* pointer) {
    QOpenGLFunctions* f = QOpenGLContext::currentContext()->functions();
    f->glVertexAttribPointer(index, size, type, normalized, stride, pointer);
    f->glEnableVertexAttribArray(index);
}

void Actor::setPointData(PointObject* pointObject,
                         const PointInputStateInfo& pointInputInfo) {
    if (pointInputInfo.dataType != DataType::POSITION_NULL) {
        pointObject->dataType = pointInputInfo.dataType;
        pointObject->positionSize = pointInputInfo.positionSize;
        pointObject->indexSize = pointInputInfo.indexSize;

        pointObject->VAO.bind();
        if (pointInputInfo.positions) {
            allocateVBO(pointObject->positionVBO, pointInputInfo.positions,
                        pointObject->positionSize * sizeof(float));
            pointObject->positionVBO.bind();
            setVertexAttrib(0, 3, GL_FLOAT, GL_FALSE, 0, (void*) 0);
        }
        if (pointInputInfo.colors != nullptr) {
            allocateVBO(pointObject->colorVBO, pointInputInfo.colors,
                        pointObject->positionSize * sizeof(float));
            pointObject->colorVBO.bind();
            setVertexAttrib(1, 3, GL_FLOAT, GL_FALSE, 0, (void*) 0);
        }
        if (pointInputInfo.indices != nullptr) {
            allocateVBO(pointObject->positionEBO, pointInputInfo.indices,
                        pointObject->indexSize * sizeof(float));
            pointObject->positionEBO.bind();
        }
        pointObject->VAO.release();
    }
}
void Actor::setLineData(LineObject* lineObject,
                        const LineInputStateInfo& lineInputInfo) {
    if (lineInputInfo.dataType != DataType::POSITION_NULL) {
        lineObject->dataType = lineInputInfo.dataType;
        lineObject->positionSize = lineInputInfo.positionSize;
        lineObject->indexSize = lineInputInfo.indexSize;

        lineObject->VAO.bind();
        if (lineInputInfo.positions) {
            allocateVBO(lineObject->positionVBO, lineInputInfo.positions,
                        lineObject->positionSize * sizeof(float));
            lineObject->positionVBO.bind();
            setVertexAttrib(0, 3, GL_FLOAT, GL_FALSE, 0, (void*) 0);
        }
        if (lineInputInfo.colors != nullptr) {
            allocateVBO(lineObject->colorVBO, lineInputInfo.colors,
                lineInputInfo.positionSize * sizeof(float));
            lineObject->colorVBO.bind();
            setVertexAttrib(1, 3, GL_FLOAT, GL_FALSE, 0, (void*) 0);
        }
        if (lineInputInfo.indices != nullptr) {
            allocateVBO(lineObject->positionEBO, lineInputInfo.indices,
                lineInputInfo.indexSize * sizeof(uint32_t));
            lineObject->positionEBO.bind();
        }
        lineObject->VAO.release();
    }
}
void Actor::setTriangleData(TriangleObject* triangleObject,
                            const TriangleInputStateInfo& triangleInputInfo) {

    if (triangleInputInfo.dataType != DataType::POSITION_NULL ||
        triangleInputInfo.quadDataType != DataType::POSITION_NULL) {
        triangleObject->dataType = triangleInputInfo.dataType;
        triangleObject->quadDataType = triangleInputInfo.quadDataType;
        triangleObject->positionSize = triangleInputInfo.positionSize;
        triangleObject->indexSize = triangleInputInfo.indexSize;
        triangleObject->quadIndexSize = triangleInputInfo.quadIndexSize;

        // Allocate data
        allocateVBO(triangleObject->positionVBO, triangleInputInfo.positions,
                    triangleObject->positionSize * sizeof(float));
        allocateVBO(triangleObject->colorVBO, triangleInputInfo.colors,
                    triangleObject->positionSize * sizeof(float));
        allocateVBO(triangleObject->normalVBO, triangleInputInfo.normals,
                    triangleObject->positionSize * sizeof(float));
        allocateVBO(triangleObject->textureVBO, triangleInputInfo.textures,
                    triangleObject->positionSize * sizeof(float));
        allocateVBO(triangleObject->positionEBO, triangleInputInfo.indices,
                    triangleInputInfo.indexSize * sizeof(float));
        allocateVBO(triangleObject->quadPositionEBO,
                    triangleInputInfo.quadIndices,
                    triangleInputInfo.quadIndexSize * sizeof(float));

        // Set triangle vertex attribute
        triangleObject->VAO.bind();
        if (triangleInputInfo.positions != nullptr) {
            triangleObject->positionVBO.bind();
            setVertexAttrib(0, 3, GL_FLOAT, GL_FALSE, 0, (void*) 0);
        }
        if (triangleInputInfo.colors != nullptr) {
            triangleObject->colorVBO.bind();
            setVertexAttrib(1, 3, GL_FLOAT, GL_FALSE, 0, (void*) 0);
        }
        if (triangleInputInfo.normals != nullptr) {
            triangleObject->normalVBO.bind();
            setVertexAttrib(2, 3, GL_FLOAT, GL_FALSE, 0, (void*) 0);
        }
        if (triangleInputInfo.textures != nullptr) {
            triangleObject->textureVBO.bind();
            setVertexAttrib(3, 2, GL_FLOAT, GL_FALSE, 0, (void*) 0);
        }
        if (triangleInputInfo.indices != nullptr) {
            triangleObject->positionEBO.bind();
        }
        triangleObject->VAO.release();

        // Set quad vertex attribute
        triangleObject->quadVAO.bind();
        if (triangleInputInfo.positions != nullptr) {
            triangleObject->positionVBO.bind();
            setVertexAttrib(0, 3, GL_FLOAT, GL_FALSE, 0, (void*) 0);
        }
        if (triangleInputInfo.colors != nullptr) {
            triangleObject->colorVBO.bind();
            setVertexAttrib(1, 3, GL_FLOAT, GL_FALSE, 0, (void*) 0);
        }
        if (triangleInputInfo.normals != nullptr) {
            triangleObject->normalVBO.bind();
            setVertexAttrib(2, 3, GL_FLOAT, GL_FALSE, 0, (void*) 0);
        }
        if (triangleInputInfo.textures != nullptr) {
            triangleObject->textureVBO.bind();
            setVertexAttrib(3, 2, GL_FLOAT, GL_FALSE, 0, (void*) 0);
        }
        if (triangleInputInfo.quadIndices != nullptr) {
            triangleObject->quadPositionEBO.bind();
        }
        triangleObject->quadVAO.release();
    }
}

int Actor::addPointObject(const PointInputStateInfo& pointInputInfo) {
    auto pointObject = new PointObject();
    pointObject->create();
    setPointData(pointObject, pointInputInfo);
    addiPoint[nextPointID] = pointObject;
    return nextPointID++;
}
int Actor::addLineObject(const LineInputStateInfo& lineInputInfo) {
    auto lineObject = new LineObject();
    lineObject->create();
    setLineData(lineObject, lineInputInfo);
    addiLine[nextLineID] = lineObject;
    return nextLineID++;
}
int Actor::addTriangleObject(const TriangleInputStateInfo& triangleInputInfo) {
    auto triangleObject = new TriangleObject();
    triangleObject->create();
    setTriangleData(triangleObject, triangleInputInfo);
    addiTriangle[nextTriangleID] = triangleObject;
    return nextTriangleID++;
}
bool Actor::removePointObject(int pointObjectIndex) {
    if (addiPoint.find(pointObjectIndex) == addiPoint.end()) {
        return false;
    } else {
        addiPoint.erase(pointObjectIndex);
        return true;
    }
}
bool Actor::removeLineObject(int lineObjectIndex) {
    if (addiLine.find(lineObjectIndex) == addiLine.end()) {
        return false;
    } else {
        addiLine.erase(lineObjectIndex);
        return true;
    }
}
bool Actor::removeTriangleObject(int triangleObjectIndex) {
    if (addiTriangle.find(triangleObjectIndex) == addiTriangle.end()) {
        return false;
    } else {
        addiTriangle.erase(triangleObjectIndex);
        return true;
    }
}

void Actor::setUniformColorLocation(GLint _colorLocation) {
    this->colorLocation = _colorLocation;
}

void Actor::occlusionCulling() {
    if (!isAccelerate) { return; }

    // occlusion query
    glDepthMask(GL_FALSE);
    glColorMask(GL_FALSE, GL_FALSE, GL_FALSE, GL_FALSE);
    for (auto node: octree->getLeafNodes()) {
        glBeginQuery(GL_SAMPLES_PASSED, node->occlusionQuery);
        node->drawBox();
        glEndQuery(GL_SAMPLES_PASSED);
    }
    glDepthMask(GL_TRUE);
    glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);

    // save visible nodes
    visibleNodes.clear();
    visibleNodes.reserve(octree->getLeafNodes().size());
    invisibleNodes.clear();
    invisibleNodes.reserve(octree->getLeafNodes().size());
    for (auto node: octree->getLeafNodes()) {
        uint32_t count = 1000;
        GLint queryReady = false;
        do {
            glGetQueryObjectiv(node->occlusionQuery, GL_QUERY_RESULT_AVAILABLE,
                               &queryReady);
        } while (!queryReady);

        GLint samples = 0;
        if (queryReady) {
            glGetQueryObjectiv(node->occlusionQuery, GL_QUERY_RESULT, &samples);
            if (samples > 0) {
                visibleNodes.push_back(node);
            } else {
                invisibleNodes.push_back(node);
            }
        }
    }
}

} // namespace iGameRenderer
