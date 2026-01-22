//
// Created by m_ky on 2024/6/7.
//

/**
 * @class   iGameBillboardTextActor
 * @brief   iGameBillboardTextActor's brief
 */

#include "iGameBillboardTextActor.h"

#include <QImage>
#include <QOpenGLTexture>
#include <QPainter>

namespace iGameRenderer
{
billboardTextActor::billboardTextActor(int _centerX, int _centerY,
                                       bool _visibility)
    : centerX(_centerX), centerY(_centerY), visibility(_visibility) {
    initialize();
}
billboardTextActor::~billboardTextActor() {
    fontTextureVAO.destroy();
    textureCoordVBO.destroy();
    worldCoordVBO.destroy();
    fontTextureEBO.destroy();
    for (auto& texture: textures) delete texture;
}

void billboardTextActor::initialize() {
    fontTextureVAO.create();
    textureCoordVBO.create();
    worldCoordVBO.create();
    fontTextureEBO.create();


    Viewport[0] = centerX - 100;
    Viewport[1] = centerY - 100;
    Viewport[2] = centerX + 100;
    Viewport[3] = centerY + 100;

    QImage img(128, 128, QImage::Format_ARGB32);
    img.fill(Qt::transparent); // 透明背景

    QPainter painter;
    painter.begin(&img);
    painter.setRenderHint(QPainter::Antialiasing);
    //        painter.setPen(Qt::white);
    painter.setPen(Qt::red);
    painter.setFont(QFont("Helvetica", 128));
    painter.drawText(img.rect(), Qt::AlignCenter, "X");
    painter.end();
    textures[0] = new QOpenGLTexture(img);

    img.fill(Qt::transparent);
    painter.begin(&img);
    painter.setRenderHint(QPainter::Antialiasing);
    //        painter.setPen(Qt::white);
    painter.setPen(Qt::green);
    painter.setFont(QFont("Helvetica", 128));
    painter.drawText(img.rect(), Qt::AlignCenter, "Y");
    painter.end();

    textures[1] = new QOpenGLTexture(img);
    img.fill(Qt::transparent);
    painter.begin(&img);
    painter.setRenderHint(QPainter::Antialiasing);
    //        painter.setPen(Qt::white);
    painter.setPen(Qt::blue);
    painter.setFont(QFont("Helvetica", 128));
    painter.drawText(img.rect(), Qt::AlignCenter, "Z");
    painter.end();
    textures[2] = new QOpenGLTexture(img);


    std::vector<float> fontVertices{
            /* x, y, z, u, v */
            /* x-axis */
            0, 0, 0, 0.24, 0, 0, 0, 0.24, 0, 0.24, 0.24, 0,

            //            shaftLength + arrowSize * 0, arrowSize + arrowSize * 0, originSize + 0.1f                       , 0.f, 0.f,
            //            shaftLength + arrowSize * textureSize, arrowSize + arrowSize * 0, originSize + 0.1f             , 1.f, 0.f,
            //            shaftLength + arrowSize * 0, arrowSize + arrowSize * textureSize, originSize + 0.1f             , 0.f, 1.f,
            //            shaftLength + arrowSize * textureSize, arrowSize + arrowSize * textureSize, originSize + 0.1f   , 1.f, 1.f,
            /* y-axis */
            //            arrowSize + arrowSize * 0 + 0.1f, shaftLength + arrowSize * 0, originSize                       , 0.f, 0.f,
            //            arrowSize + arrowSize * textureSize + 0.1f, shaftLength + arrowSize * 0, originSize             , 1.f, 0.f,
            //            arrowSize + arrowSize * 0 + 0.1f, shaftLength + arrowSize * textureSize, originSize             , 0.f, 1.f,
            //            arrowSize + arrowSize * textureSize + 0.1f, shaftLength + arrowSize * textureSize, originSize   , 1.f, 1.f,
            //            /* z-axis */
            //            arrowSize + arrowSize * 0 + 0.1f, arrowSize * 0, shaftLength                                    , 0.f, 0.f,
            //            arrowSize + arrowSize * textureSize + 0.1f, arrowSize * 0, shaftLength                          , 1.f, 0.f,
            //            arrowSize + arrowSize * 0 + 0.1f, arrowSize * textureSize, shaftLength                          , 0.f, 1.f,
            //            arrowSize + arrowSize * textureSize + 0.1f, arrowSize * textureSize, shaftLength                , 1.f, 1.f,
    };

    std::vector<float> textureCoords{
            0, 0, 1, 0, 0, 1, 1, 1,

            0, 0, 1, 0, 0, 1, 1, 1,

            0, 0, 1, 0, 0, 1, 1, 1,
    };
    std::vector<uint32_t> fontIndices{
            0, 1, 2, 2, 1, 3, 4, 5, 6, 6, 5, 7, 8, 9, 10, 10, 9, 11,
    };

    // Bind Axes font texture VAO, VBO, EBO
    QOpenGLFunctions* f = QOpenGLContext::currentContext()->functions();
    fontTextureVAO.bind();

    worldCoordVBO.bind();
    worldCoordVBO.allocate(fontVertices.data(),
                           fontVertices.size() * sizeof(float));
    f->glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float),
                             (void*) nullptr);
    f->glEnableVertexAttribArray(0);

    textureCoordVBO.bind();
    textureCoordVBO.allocate(textureCoords.data(),
                             textureCoords.size() * sizeof(float));
    f->glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float),
                             (void*) nullptr);
    f->glEnableVertexAttribArray(1);
    fontTextureEBO.bind();
    fontTextureEBO.allocate(fontIndices.data(),
                            fontIndices.size() * sizeof(uint32_t));
    fontTextureVAO.release();
}

void billboardTextActor::setUniformLocation(
        GLint _textureUniformIdxLocation, const std::vector<GLint>& locations) {
    textureUniformIdxLocation = _textureUniformIdxLocation;
    shaderTextureUniformLocations = locations;
}

void billboardTextActor::draw() {
    QOpenGLFunctions* f = QOpenGLContext::currentContext()->functions();
    //    glViewport(centerX - 100, centerY - 100, centerX + 100, centerY + 100);

    fontTextureVAO.bind();
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

    glPointSize(10);
    f->glActiveTexture(GL_TEXTURE0);

    textures[0]->bind();
    f->glUniform1i(shaderTextureUniformLocations[0], 0);
    f->glUniform1i(textureUniformIdxLocation, 0);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
    //    glDrawArrays(GL_POINTS, 0, 4);
    f->glActiveTexture(GL_TEXTURE1);
    textures[0]->release();
    textures[1]->bind();
    f->glUniform1i(shaderTextureUniformLocations[1], 1);
    f->glUniform1i(textureUniformIdxLocation, 1);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT,
                   (void*) (6 * sizeof(GLuint)));
    //    glDrawArrays(GL_POINTS, 4, 4);
    f->glActiveTexture(GL_TEXTURE2);
    textures[1]->release();
    textures[2]->bind();
    f->glUniform1i(shaderTextureUniformLocations[2], 2);
    f->glUniform1i(textureUniformIdxLocation, 2);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT,
                   (void*) (12 * sizeof(GLuint)));
    //    glDrawArrays(GL_POINTS, 8, 4);
    textures[2]->release();

    fontTextureVAO.release();
}

void billboardTextActor::setVisibility(bool b) { visibility = b; }

bool billboardTextActor::getVisibility() const { return visibility; }

void billboardTextActor::update(const QMatrix4x4& _mvp,
                                const std::vector<int>& viewPort) {
    mvp = _mvp;
    inv_mvp = _mvp.inverted();

    Viewport[0] = viewPort[0];
    Viewport[1] = viewPort[1];
    Viewport[2] = viewPort[2];
    Viewport[3] = viewPort[3];
    /*  Vertices sequence.
             *  2---3
             *  |\  |
             *  | \ |
             *  |  \|
             *  0---1
             * */

    std::vector<float> fontVertices;

    std::vector<QVector4D> texts = {QVector4D{1.1, 0.1, -0.1, 1},
                                    QVector4D{0.0, 1.3, 0.0, 1},
                                    QVector4D{0.1, 0.0, 1.1, 1}};

    fontVertices.reserve(36);
    for (auto& text: texts) {
        QVector4D dc;
        worldCoordToDisplayCoord(text, dc);

        QVector4D tmpWc;

        //  first point
        displayCoordToWorldCoord(dc, tmpWc);
        fontVertices.push_back(tmpWc.x()), fontVertices.push_back(tmpWc.y()),
                fontVertices.push_back(tmpWc.z());

        // second point
        dc.setX(dc.x() + 20);
        displayCoordToWorldCoord(dc, tmpWc);
        fontVertices.push_back(tmpWc.x()), fontVertices.push_back(tmpWc.y()),
                fontVertices.push_back(tmpWc.z());

        // third point
        dc.setX(dc.x() - 20);
        dc.setY(dc.y() + 20);
        displayCoordToWorldCoord(dc, tmpWc);
        fontVertices.push_back(tmpWc.x()), fontVertices.push_back(tmpWc.y()),
                fontVertices.push_back(tmpWc.z());

        // fourth point
        dc.setX(dc.x() + 20);
        displayCoordToWorldCoord(dc, tmpWc);
        fontVertices.push_back(tmpWc.x()), fontVertices.push_back(tmpWc.y()),
                fontVertices.push_back(tmpWc.z());
    }

    QOpenGLFunctions* f = QOpenGLContext::currentContext()->functions();
    worldCoordVBO.bind();
    worldCoordVBO.allocate(fontVertices.data(),
                           fontVertices.size() * sizeof(float));
    f->glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float),
                             (void*) nullptr);
    f->glEnableVertexAttribArray(0);
}

void billboardTextActor::displayCoordToWorldCoord(QVector4D& dc,
                                                  QVector4D& wc) {
    float t[4] = {dc.x(), dc.y(), dc.z(), 1};

    //  reverse of viewPort transport
    t[0] = (t[0] - Viewport[0]) / (0.5 * Viewport[2]) - 1;
    t[1] = 1.f - (t[1] - Viewport[1]) / (0.5 * Viewport[3]);
    wc = inv_mvp * QVector4D(t[0], t[1], t[2], t[3]);
    wc /= wc.w();
}

void billboardTextActor::worldCoordToDisplayCoord(QVector4D& wc,
                                                  QVector4D& dc) {
    dc = mvp * wc;
    dc /= dc.w();

    //  x = (x + 1) / 2 * width + bottom_left_x
    dc.setX((dc.x() + 1) * 0.5 * Viewport[2] + Viewport[0]);
    //  y = (1 - (y + 1) / 2) * height + bottom_left_y
    dc.setY((1 - (dc.y() + 1) * 0.5) * Viewport[3] + Viewport[1]);
}


} // namespace iGameRenderer
