#include "iGameRendererOctree.h"

namespace iGameRenderer
{

// iGameRendererOctreeNode
iGameRendererOctreeNode::iGameRendererOctreeNode(const igm::vec3& center,
                                                 float size, float radius)
    : center(center), size(size), radius(radius) {
    std::fill(children.begin(), children.end(), nullptr);
}

iGameRendererOctreeNode::~iGameRendererOctreeNode() {
    if (isLeaf) {
        triangleObject.destroy();
        boxObject.destroy();
    }
}

void iGameRendererOctreeNode::TriangleObject::create() {
    VAO.create();
    positionVBO.create();
    colorVBO.create();
    normalVBO.create();
    textureVBO.create();
    positionEBO.create();
}

void iGameRendererOctreeNode::TriangleObject::destroy() {
    VAO.destroy();
    positionVBO.destroy();
    colorVBO.destroy();
    normalVBO.destroy();
    textureVBO.destroy();
    positionEBO.destroy();
}

void iGameRendererOctreeNode::BoxObject::create() {
    VAO.create();
    positionVBO.create();
    positionEBO.create();
}

void iGameRendererOctreeNode::BoxObject::destroy() {
    VAO.destroy();
    positionVBO.destroy();
    positionEBO.destroy();
}

void iGameRendererOctreeNode::mapRenderDataToLeafNode(
        const TriangleInputStateInfo& triangleInputInfo,
        std::vector<uint32_t> indices) {
    std::set<uint32_t> oldIndexSet;
    std::map<uint32_t, uint32_t> oldToNewIndex;

    for (uint32_t i = 0; i < indices.size(); i += 3) {
        for (uint32_t j = 0; j < 3; ++j) {
            auto index = indices[i + j];
            if (oldIndexSet.find(index) == oldIndexSet.end()) {
                oldIndexSet.insert(index);
                oldToNewIndex[index] = oldIndexSet.size() - 1;
                for (int k = 0; k < 3; ++k) {
                    renderInfo.positions.push_back(
                            triangleInputInfo.positions[index * 3 + k]);
                    //info.triangleColors.push_back(
                    //        triangleInfo.colors[index * 3 + k]);
                    //info.triangleNormals.push_back(
                    //        triangleInfo.normals[index * 3 + k]);
                    //info.triangleTextures.push_back(
                    //        triangleInfo.textures[index * 3 + k]);
                }
            }
            renderInfo.indices.push_back(oldToNewIndex[index]);
        }
    }

    // create real data VAO, VBO, EBO
    triangleObject.create();
    triangleObject.VAO.bind();

    triangleObject.dataType = triangleInputInfo.dataType;
    triangleObject.positionSize = renderInfo.positions.size();
    triangleObject.indexSize = renderInfo.indices.size();

    // Allocate data
    allocateVBO(triangleObject.positionVBO, renderInfo.positions.data(),
                triangleObject.positionSize * sizeof(float));
    //allocateVBO(triangleObject.colorVBO, renderInfo.colors.data(),
    //            triangleObject.positionSize * sizeof(float));
    //allocateVBO(triangleObject.normalVBO, renderInfo.normals.data(),
    //            triangleObject.positionSize * sizeof(float));
    //allocateVBO(triangleObject.textureVBO, renderInfo.textures.data(),
    //            triangleObject.positionSize * sizeof(float));
    allocateVBO(triangleObject.positionEBO, renderInfo.indices.data(),
                triangleObject.indexSize * sizeof(uint32_t));

    // Set triangle vertex attribute
    if (triangleInputInfo.positions != nullptr) {
        triangleObject.positionVBO.bind();
        setVertexAttrib(0, 3, GL_FLOAT, GL_FALSE, 0, (void*) 0);
    }
    //if (triangleInputInfo.colors != nullptr) {
    //    triangleObject.colorVBO.bind();
    //    setVertexAttrib(1, 3, GL_FLOAT, GL_FALSE, 0, (void*) 0);
    //}
    //if (triangleInputInfo.normals != nullptr) {
    //    triangleObject.normalVBO.bind();
    //    setVertexAttrib(2, 3, GL_FLOAT, GL_FALSE, 0, (void*) 0);
    //}
    //if (triangleInputInfo.textures != nullptr) {
    //    triangleObject.textureVBO.bind();
    //    setVertexAttrib(3, 2, GL_FLOAT, GL_FALSE, 0, (void*) 0);
    //}
    if (triangleInputInfo.indices != nullptr) {
        triangleObject.positionEBO.bind();
    }

    triangleObject.VAO.release();

    // bind box data
    boxObject.create();
    boxObject.VAO.bind();

    // create cube VAO, VBO, EBO
    igm::vec3 cubeVertices[8] = {
            {center.x - size / 2, center.y - size / 2, center.z - size / 2},
            {center.x + size / 2, center.y - size / 2, center.z - size / 2},
            {center.x + size / 2, center.y + size / 2, center.z - size / 2},
            {center.x - size / 2, center.y + size / 2, center.z - size / 2},
            {center.x - size / 2, center.y - size / 2, center.z + size / 2},
            {center.x + size / 2, center.y - size / 2, center.z + size / 2},
            {center.x + size / 2, center.y + size / 2, center.z + size / 2},
            {center.x - size / 2, center.y + size / 2, center.z + size / 2}};

    uint32_t cubeIndices[36] = {0, 1, 2, 2, 3, 0, 4, 5, 6, 6, 7, 4,
                                0, 3, 7, 7, 4, 0, 1, 5, 6, 6, 2, 1,
                                3, 2, 6, 6, 7, 3, 0, 1, 5, 5, 4, 0};

    boxObject.positionSize = 24;
    boxObject.indexSize = 36;

    // Allocate data
    allocateVBO(boxObject.positionVBO, cubeVertices[0].data(),
                boxObject.positionSize * sizeof(float));
    allocateVBO(boxObject.positionEBO, cubeIndices,
                boxObject.indexSize * sizeof(uint32_t));

    // Set triangle vertex attribute
    boxObject.positionVBO.bind();
    setVertexAttrib(0, 3, GL_FLOAT, GL_FALSE, 0, (void*) 0);
    boxObject.positionEBO.bind();

    boxObject.VAO.release();
}

void iGameRendererOctreeNode::allocateVBO(QOpenGLBuffer& vbo, const void* data,
                                          int size) {
    if (data != nullptr) {
        vbo.bind();
        vbo.allocate(data, size);
    }
}

void iGameRendererOctreeNode::setVertexAttrib(GLuint index, int size,
                                              GLenum type, GLboolean normalized,
                                              GLsizei stride,
                                              const void* pointer) {
    QOpenGLFunctions* f = QOpenGLContext::currentContext()->functions();
    f->glVertexAttribPointer(index, size, type, normalized, stride, pointer);
    f->glEnableVertexAttribArray(index);
}

void iGameRendererOctreeNode::drawTriangles() {
    static const auto draw = [](TriangleObject* triangleObject) {
        triangleObject->VAO.bind();
        switch (triangleObject->dataType) {
            case DataType::POSITION_NULL:
                break;
            case DataType::POSITION_ARRAY:
                glDrawArrays(GL_TRIANGLES, 0, triangleObject->positionSize / 3);
                break;
            case DataType::POSITION_ELEMENT:
                glDrawElements(GL_TRIANGLES, triangleObject->indexSize,
                               GL_UNSIGNED_INT, 0);
                break;
        }
        triangleObject->VAO.release();
    };

    // draw raw data
    draw(&triangleObject);
}
void iGameRendererOctreeNode::drawBox() {
    boxObject.VAO.bind();
    glDrawElements(GL_TRIANGLES, boxObject.indexSize, GL_UNSIGNED_INT, 0);
    boxObject.VAO.release();
}

// iGameRendererOctree
iGameRendererOctree::iGameRendererOctree(
        const TriangleInputStateInfo& triangleInputInfo,
        int maxTrianglesPerNode)
    : maxTrianglesPerNode(maxTrianglesPerNode),
      triangleInputInfo(triangleInputInfo) {
    initializeOpenGLFunctions();

    // calculate bounding-box
    igm::vec3 min(FLT_MAX);
    igm::vec3 max(-FLT_MAX);
    for (uint64_t i = 0; i < triangleInputInfo.positionSize; i += 3) {
        igm::vec3 point = {triangleInputInfo.positions[i + 0],
                           triangleInputInfo.positions[i + 1],
                           triangleInputInfo.positions[i + 2]};
        min = igm::min(min, point);
        max = igm::max(max, point);
    }

    igm::vec3 center = (min + max) / 2;
    float size = std::max({max.x - min.x, max.y - min.y, max.z - min.z});
    float radius = (max - min).length() / 2;
    rootNode = std::make_unique<iGameRendererOctreeNode>(center, size, radius);
    std::vector<uint32_t> triangleIndices(triangleInputInfo.indices,
                                          triangleInputInfo.indices +
                                                  triangleInputInfo.indexSize);

    std::cout << "[  Debug] iGameRenderer start build octree.\n";
    auto FormatTime = [](size_t size) -> std::string {
        if (size < 1000) return std::to_string(size) + "ms";
        else if (size < 1000ull * 1000)
            return std::to_string(size / 1000.) + "s";
        else
            return std::to_string(size / 1024. / 1024) + "m";
    };
    clock_t start, end;
    start = clock();

    buildOctree(rootNode, triangleIndices);
    generateOcclusionQueries();

    end = clock();
    std::cout << std::format(
            "[  Debug] iGameRenderer build octree [time: {}]\n",
            FormatTime(end - start));
}

iGameRendererOctree::~iGameRendererOctree() {
    for (auto node: leafNodes) { glDeleteQueries(1, &node->occlusionQuery); }
}

void iGameRendererOctree::buildOctree(
        std::unique_ptr<iGameRendererOctreeNode>& node,
        const std::vector<uint32_t>& triangleIndices) {
    // if is leaf node
    if (triangleIndices.size() <= maxTrianglesPerNode * 3) {
        node->mapRenderDataToLeafNode(triangleInputInfo, triangleIndices);
        this->leafNodes.push_back(node.get());
        return;
    }

    float halfSize = node->size / 2;
    float halfRadius = node->radius / 2;
    std::array<igm::vec3, 8> offsets = {
            igm::vec3{-0.5f, -0.5f, -0.5f}, igm::vec3{0.5f, -0.5f, -0.5f},
            igm::vec3{-0.5f, 0.5f, -0.5f},  igm::vec3{0.5f, 0.5f, -0.5f},
            igm::vec3{-0.5f, -0.5f, 0.5f},  igm::vec3{0.5f, -0.5f, 0.5f},
            igm::vec3{-0.5f, 0.5f, 0.5f},   igm::vec3{0.5f, 0.5f, 0.5f}};

    std::array<std::vector<uint32_t>, 8> childTriangleIndices;

    for (uint32_t i = 0; i < triangleIndices.size(); i += 3) {
        std::array<uint32_t, 3> triVertexIndex{triangleIndices[i],
                                               triangleIndices[i + 1],
                                               triangleIndices[i + 2]};

        std::array<igm::vec3, 3> triVertices{getVertex(triVertexIndex[0]),
                                             getVertex(triVertexIndex[1]),
                                             getVertex(triVertexIndex[2])};

        for (size_t childID = 0; childID < 8; ++childID) {
            igm::vec3 childCenter = node->center + offsets[childID] * halfSize;
            if (triangleInBox(triVertices, childCenter, halfSize)) {
                childTriangleIndices[childID].push_back(triVertexIndex[0]);
                childTriangleIndices[childID].push_back(triVertexIndex[1]);
                childTriangleIndices[childID].push_back(triVertexIndex[2]);
            }
        }
    }

    for (size_t childID = 0; childID < 8; ++childID) {
        if (!childTriangleIndices[childID].empty()) {
            igm::vec3 childCenter = node->center + offsets[childID] * halfSize;
            node->children[childID] = std::make_unique<iGameRendererOctreeNode>(
                    childCenter, halfSize, halfRadius);
            buildOctree(node->children[childID], childTriangleIndices[childID]);
        }
    }
}

const iGameRendererOctreeNode* iGameRendererOctree::getRoot() const {
    return rootNode.get();
}

const std::vector<iGameRendererOctreeNode*>&
iGameRendererOctree::getLeafNodes() const {
    return leafNodes;
}


igm::vec3 iGameRendererOctree::getVertex(uint32_t index) const {
    return igm::vec3{triangleInputInfo.positions[index * 3],
                     triangleInputInfo.positions[index * 3 + 1],
                     triangleInputInfo.positions[index * 3 + 2]};
}

bool iGameRendererOctree::triangleInBox(
        const std::array<igm::vec3, 3>& triVertices, const igm::vec3& boxCenter,
        float boxSize) const {
    igm::vec3 boxMin =
            boxCenter - igm::vec3{boxSize / 2, boxSize / 2, boxSize / 2};
    igm::vec3 boxMax =
            boxCenter + igm::vec3{boxSize / 2, boxSize / 2, boxSize / 2};

    for (const auto& v: triVertices) {
        if (v.x >= boxMin.x && v.x <= boxMax.x && v.y >= boxMin.y &&
            v.y <= boxMax.y && v.z >= boxMin.z && v.z <= boxMax.z) {
            return true;
        }
    }
    return false;
}

void iGameRendererOctree::generateOcclusionQueries() {
    // Obtain the number of leaf nodes
    size_t numLeafNodes = this->leafNodes.size();

    // Assign query objects
    std::vector<GLuint> queries(numLeafNodes);
    glCreateQueries(GL_SAMPLES_PASSED, numLeafNodes, queries.data());

    // Assign query objects to each leaf node
    for (size_t i = 0; i < numLeafNodes; ++i) {
        this->leafNodes[i]->occlusionQuery = queries[i];
    }
}

} // namespace iGameRenderer
