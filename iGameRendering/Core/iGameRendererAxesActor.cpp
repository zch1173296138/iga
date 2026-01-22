//
// Created by Sumzeek on 5/21/2024.
//

#include "iGameRendererAxesActor.h"


namespace iGameRenderer
{
AxesActor::AxesActor(int x, int y) : centerX(x), centerY(y) { initialize(); }

AxesActor::AxesActor(int x, int y, bool visibility)
    : centerX(x), centerY(y), visibility(visibility) {
    initialize();
}

AxesActor::~AxesActor() {
    vertexVBO.destroy();
    colorVBO.destroy();
    triVAO.destroy();
    triEBO.destroy();
    quadVAO.destroy();
    quadEBO.destroy();
}
void AxesActor::initialize() {
    vertexVBO.create();
    colorVBO.create();
    triVAO.create();
    triEBO.create();
    quadVAO.create();
    quadEBO.create();

    // generate axis VBO data
    std::vector<igm::vec3> vertices;
    std::vector<igm::vec3> colors;
    std::vector<uint32_t> triangleIndices{8,  9,  12, 9,  10, 12, 10, 11, 12,
                                          11, 8,  12, 21, 22, 25, 22, 23, 25,
                                          23, 24, 25, 24, 22, 25, 34, 35, 38,
                                          35, 36, 38, 36, 37, 38, 37, 34, 38};
    std::vector<uint32_t> quadrilateralIndices{
            0,  1,  5,  4,  1,  2,  6,  5,  2,  3,  7,  6,  3,  0,  4,  7,  8,
            9,  10, 11, 13, 14, 18, 17, 14, 15, 19, 18, 15, 16, 20, 19, 16, 13,
            17, 20, 21, 22, 23, 24, 26, 27, 31, 30, 27, 28, 32, 31, 28, 29, 33,
            32, 29, 26, 30, 33, 34, 35, 36, 37, 39, 40, 41, 42, 41, 42, 46, 45,
            45, 46, 43, 44, 43, 44, 40, 39, 39, 42, 46, 43, 40, 41, 45, 44};
    requestData(vertices, colors);
    vertexVBO.bind();
    vertexVBO.allocate(vertices.data(), vertices.size() * sizeof(igm::vec3));
    colorVBO.bind();
    colorVBO.allocate(colors.data(), colors.size() * sizeof(igm::vec3));
    triEBO.bind();
    triEBO.allocate(triangleIndices.data(),
                    triangleIndices.size() * sizeof(uint32_t));
    quadEBO.bind();
    quadEBO.allocate(quadrilateralIndices.data(),
                     quadrilateralIndices.size() * sizeof(uint32_t));

    // bind vertex attribute pointer to VAO
    QOpenGLFunctions* f = QOpenGLContext::currentContext()->functions();
    auto setupVertexAttribs = [&]() {
        vertexVBO.bind();
        f->glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, (void*) 0);
        f->glEnableVertexAttribArray(0);
        colorVBO.bind();
        f->glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 0, (void*) 0);
        f->glEnableVertexAttribArray(1);
    };

    // bind triangle VAO
    triVAO.bind();
    setupVertexAttribs();
    triEBO.bind();
    triVAO.release();

    // bind quadrilateral VAO
    quadVAO.bind();
    setupVertexAttribs();
    quadEBO.bind();
    quadVAO.release();
}

void AxesActor::draw() {
    glViewport(centerX - 100, centerY - 100, centerX + 100, centerY + 100);

    triVAO.bind();
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    glDrawElements(GL_TRIANGLES, 39, GL_UNSIGNED_INT, 0);
    triVAO.release();

    quadVAO.bind();
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    glDrawElements(GL_QUADS, 84, GL_UNSIGNED_INT, 0);
    quadVAO.release();
}


void AxesActor::setVisibility(bool _visibility) {
    this->visibility = _visibility;
}

void AxesActor::requestData(std::vector<igm::vec3>& vertices,
                            std::vector<igm::vec3>& colors) {
    vertices.resize(47);
    colors.resize(47);
    // x-axis
    vertices[0] = igm::vec3{0.0f, -shaftSize, shaftSize};
    vertices[1] = igm::vec3{0.0f, -shaftSize, -shaftSize};
    vertices[2] = igm::vec3{0.0f, shaftSize, -shaftSize};
    vertices[3] = igm::vec3{0.0f, shaftSize, shaftSize};
    vertices[4] = igm::vec3{shaftLength, -shaftSize, shaftSize};
    vertices[5] = igm::vec3{shaftLength, -shaftSize, -shaftSize};
    vertices[6] = igm::vec3{shaftLength, shaftSize, -shaftSize};
    vertices[7] = igm::vec3{shaftLength, shaftSize, shaftSize};
    vertices[8] = igm::vec3{shaftLength, -arrowSize, arrowSize};
    vertices[9] = igm::vec3{shaftLength, -arrowSize, -arrowSize};
    vertices[10] = igm::vec3{shaftLength, arrowSize, -arrowSize};
    vertices[11] = igm::vec3{shaftLength, arrowSize, arrowSize};
    vertices[12] = igm::vec3{shaftLength + arrowSize * 2, 0.0f, 0.0f};
    for (int i = 0; i <= 12; ++i) { colors[i] = igm::vec3{1.0f, 0.0f, 0.0f}; }
    // y-axis
    vertices[13] = igm::vec3{-shaftSize, 0.0f, shaftSize};
    vertices[14] = igm::vec3{shaftSize, 0.0f, shaftSize};
    vertices[15] = igm::vec3{shaftSize, 0.0f, -shaftSize};
    vertices[16] = igm::vec3{-shaftSize, 0.0f, -shaftSize};
    vertices[17] = igm::vec3{-shaftSize, shaftLength, shaftSize};
    vertices[18] = igm::vec3{shaftSize, shaftLength, shaftSize};
    vertices[19] = igm::vec3{shaftSize, shaftLength, -shaftSize};
    vertices[20] = igm::vec3{-shaftSize, shaftLength, -shaftSize};
    vertices[21] = igm::vec3{-arrowSize, shaftLength, arrowSize};
    vertices[22] = igm::vec3{arrowSize, shaftLength, arrowSize};
    vertices[23] = igm::vec3{arrowSize, shaftLength, -arrowSize};
    vertices[24] = igm::vec3{-arrowSize, shaftLength, -arrowSize};
    vertices[25] = igm::vec3{0.0f, shaftLength + arrowSize * 2, 0.0f};
    for (int i = 13; i <= 25; ++i) { colors[i] = igm::vec3{0.0f, 1.0f, 0.0f}; }
    // z-axis
    vertices[26] = igm::vec3{-shaftSize, shaftSize, 0.0f};
    vertices[27] = igm::vec3{shaftSize, shaftSize, 0.0f};
    vertices[28] = igm::vec3{shaftSize, -shaftSize, 0.0f};
    vertices[29] = igm::vec3{-shaftSize, -shaftSize, 0.0f};
    vertices[30] = igm::vec3{-shaftSize, shaftSize, shaftLength};
    vertices[31] = igm::vec3{shaftSize, shaftSize, shaftLength};
    vertices[32] = igm::vec3{shaftSize, -shaftSize, shaftLength};
    vertices[33] = igm::vec3{-shaftSize, -shaftSize, shaftLength};
    vertices[34] = igm::vec3{-arrowSize, arrowSize, shaftLength};
    vertices[35] = igm::vec3{arrowSize, arrowSize, shaftLength};
    vertices[36] = igm::vec3{arrowSize, -arrowSize, shaftLength};
    vertices[37] = igm::vec3{-arrowSize, -arrowSize, shaftLength};
    vertices[38] = igm::vec3{0.0f, 0.0f, shaftLength + arrowSize * 2};
    for (int i = 26; i <= 38; ++i) { colors[i] = igm::vec3{0.0f, 0.0f, 1.0f}; }
    // origin
    vertices[39] = igm::vec3{-originSize, -originSize, originSize};
    vertices[40] = igm::vec3{originSize, -originSize, originSize};
    vertices[41] = igm::vec3{originSize, originSize, originSize};
    vertices[42] = igm::vec3{-originSize, originSize, originSize};
    vertices[43] = igm::vec3{-originSize, -originSize, -originSize};
    vertices[44] = igm::vec3{originSize, -originSize, -originSize};
    vertices[45] = igm::vec3{originSize, originSize, -originSize};
    vertices[46] = igm::vec3{-originSize, originSize, -originSize};
    for (int i = 39; i <= 46; ++i) { colors[i] = igm::vec3{1.0f, 1.0f, 1.0f}; }
}


} // namespace iGameRenderer
