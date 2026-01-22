//
// Created by Sumzeek on 4/12/2024.
//

#include "iGameRendererOpenGL.h"

#include <QImage>
#include <QOpenGLTexture>
#include <QPainter>
namespace iGameRenderer
{
OpenGLRenderer::OpenGLRenderer() {
    // interactor
    interactor.width = &SCR_WIDTH;
    interactor.height = &SCR_HEIGHT;
    interactor.devicePixelRatio = &SCR_PIXELRATIO;
    interactor.mvp = &mvp;
    interactor.modelRotate = &modelRotate;
    interactor.camera = &camera;
}

void OpenGLRenderer::initialize() {
    initOpenGL();
    initAxes();
}

void OpenGLRenderer::initOpenGL() {
    initializeOpenGLFunctions();

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_MULTISAMPLE);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // load main shader
    QString vertexShaderSource =
            (std::string(SHADER_SOURCE_DIR) + "/OpenGL/shader.vert").c_str();
    QOpenGLShader vertexShader(QOpenGLShader::Vertex);
    vertexShader.compileSourceFile(vertexShaderSource);
    QString fragShaderSource =
            (std::string(SHADER_SOURCE_DIR) + "/OpenGL/shader.frag").c_str();
    QOpenGLShader fragmentShader(QOpenGLShader::Fragment);
    fragmentShader.compileSourceFile(fragShaderSource);
    patchShader.addShader(&vertexShader);
    patchShader.addShader(&fragmentShader);
    patchShader.link();

    // load wireframe shader
    QString wireframeVertShaderSource =
            (std::string(SHADER_SOURCE_DIR) + "/OpenGL/wireframe.vert").c_str();
    QOpenGLShader wireframeVertShader(QOpenGLShader::Vertex);
    wireframeVertShader.compileSourceFile(wireframeVertShaderSource);
    QString wireframeGeomShaderSource =
            (std::string(SHADER_SOURCE_DIR) + "/OpenGL/wireframe.geom").c_str();
    QOpenGLShader wireframeGeomShader(QOpenGLShader::Geometry);
    wireframeGeomShader.compileSourceFile(wireframeGeomShaderSource);
    QString wireframeFragShaderSource =
            (std::string(SHADER_SOURCE_DIR) + "/OpenGL/wireframe.frag").c_str();
    QOpenGLShader wireframeFragShader(QOpenGLShader::Fragment);
    wireframeFragShader.compileSourceFile(wireframeFragShaderSource);
    wireframeShader.addShader(&wireframeVertShader);
    wireframeShader.addShader(&wireframeGeomShader);
    wireframeShader.addShader(&wireframeFragShader);
    wireframeShader.link();

    // load pure color shader
    QString pureColorShaderSource =
            (std::string(SHADER_SOURCE_DIR) + "/OpenGL/pureColor.frag").c_str();
    QOpenGLShader pureColorShader(QOpenGLShader::Fragment);
    pureColorShader.compileSourceFile(pureColorShaderSource);
    pointsAndLinesShader.addShader(&vertexShader);
    pointsAndLinesShader.addShader(&pureColorShader);
    pointsAndLinesShader.link();

    // load culling shader
    QString cullingVertexShaderSource =
            (std::string(SHADER_SOURCE_DIR) + "/OpenGL/culling.vert").c_str();
    QOpenGLShader cullingVertexShader(QOpenGLShader::Vertex);
    cullingVertexShader.compileSourceFile(cullingVertexShaderSource);
    QString cullingFragShaderSource =
            (std::string(SHADER_SOURCE_DIR) + "/OpenGL/culling.frag").c_str();
    QOpenGLShader cullingFragmentShader(QOpenGLShader::Fragment);
    cullingFragmentShader.compileSourceFile(cullingFragShaderSource);
    cullingShader.addShader(&cullingVertexShader);
    cullingShader.addShader(&cullingFragmentShader);
    cullingShader.link();

    // allocate memory
    glGenBuffers(1, &mvpBlock);
    glBindBuffer(GL_UNIFORM_BUFFER, mvpBlock);
    glBufferData(GL_UNIFORM_BUFFER, sizeof(MVPMatrix), NULL, GL_STATIC_DRAW);
    glBindBuffer(GL_UNIFORM_BUFFER, 0);

    glGenBuffers(1, &uboBlock);
    glBindBuffer(GL_UNIFORM_BUFFER, uboBlock);
    glBufferData(GL_UNIFORM_BUFFER, sizeof(UniformBufferObject), NULL,
                 GL_STATIC_DRAW);
    glBindBuffer(GL_UNIFORM_BUFFER, 0);

    auto mapUniformBlock = [&](unsigned int programId,
                               const char* uniformBlockName,
                               uint32_t uniformBlockBinding,
                               unsigned int uboBlock) {
        // do not forget generate and allocate memory before map uniform block
        GLuint blockIndex = glGetUniformBlockIndex(programId, uniformBlockName);
        glUniformBlockBinding(programId, blockIndex, uniformBlockBinding);
        glBindBufferBase(GL_UNIFORM_BUFFER, uniformBlockBinding, uboBlock);
    };

    mapUniformBlock(patchShader.programId(), "MVPMatrix", 0, mvpBlock);
    mapUniformBlock(patchShader.programId(), "UniformBufferObject", 1,
                    uboBlock);

    mapUniformBlock(pointsAndLinesShader.programId(), "MVPMatrix", 0, mvpBlock);
    mapUniformBlock(pointsAndLinesShader.programId(), "UniformBufferObject", 1,
                    uboBlock);

    mapUniformBlock(cullingShader.programId(), "MVPMatrix", 0, mvpBlock);

    ubo.useColor = false;
}

void OpenGLRenderer::initAxes() {
    addAxesActor(100 * SCR_PIXELRATIO, 100 * SCR_PIXELRATIO, true);

    // init axes shader
    QString axesVertShaderSource =
            (std::string(SHADER_SOURCE_DIR) + "/OpenGL/Axis.vert").c_str();
    QOpenGLShader axesVertShader(QOpenGLShader::Vertex);
    axesVertShader.compileSourceFile(axesVertShaderSource);
    QString axesFragShaderSource =
            (std::string(SHADER_SOURCE_DIR) + "/OpenGL/Axis.frag").c_str();
    QOpenGLShader axesFragShader(QOpenGLShader::Fragment);
    axesFragShader.compileSourceFile(axesFragShaderSource);
    axesShader.addShader(&axesVertShader);
    axesShader.addShader(&axesFragShader);
    axesShader.link();
    axesShader.bind();

    QVector3D cameraPosition{0.0f, 0.0f, 3.5f};
    QMatrix4x4 view;
    view.lookAt(cameraPosition, QVector3D{0.0f, 0.0f, 0.0f},
                QVector3D{0.0f, 1.0f, 0.0f});
    axesShader.setUniformValue("view", view);
    QMatrix4x4 projection;
    projection.perspective(45.0f, 1.0f, 0.1f, 100.0f);
    axesShader.setUniformValue("proj", projection);
    axesShader.setUniformValue("viewPos", cameraPosition);

    // init axesFont shader
    billboardTextActor* billboardActor = addBillboardTextActor(
            100 * SCR_PIXELRATIO, 100 * SCR_PIXELRATIO, true);
    QOpenGLShader FVShader(QOpenGLShader::Vertex);
    FVShader.compileSourceFile(
            (std::string(SHADER_SOURCE_DIR) + "/OpenGL/fontTexture.vert")
                    .c_str());
    //  QOpenGLShader FGShader(QOpenGLShader::Geometry);
    //  FGShader.compileSourceFile((std::string(SHADER_SOURCE_DIR) + "/OpenGL/fontTexture.geom").c_str());
    QOpenGLShader FFShader(QOpenGLShader::Fragment);
    FFShader.compileSourceFile(
            (std::string(SHADER_SOURCE_DIR) + "/OpenGL/fontTexture.frag")
                    .c_str());
    fontTextureShader.addShader(&FVShader);
    //  fontTextureShader.addShader(&FGShader);
    fontTextureShader.addShader(&FFShader);
    fontTextureShader.link();
    fontTextureShader.bind();

    fontTextureShader.setUniformValue("view", view);
    fontTextureShader.setUniformValue("proj", projection);
    billboardActor->setUniformLocation(
            fontTextureShader.uniformLocation("idx"),
            {fontTextureShader.uniformLocation("textures[0]"),
             fontTextureShader.uniformLocation("textures[1]"),
             fontTextureShader.uniformLocation("textures[2]")});
}

bool OpenGLRenderer::draw() {
    glClearColor(backgroundColor.r, backgroundColor.g, backgroundColor.b, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    drawFrame();
    //test();

    return true;
}
void OpenGLRenderer::test() {
    // 100 frame
    auto start = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < 10; ++i) {
        for (int j = 0; j < 100; ++j) {
            mvp.model =
                    igm::rotate(igm::mat4(1.0f), igm::radians(360.0f) * j / 100,
                                igm::vec3(0.0f, 1.0f, 0.0f));
            glClearColor(backgroundColor.r, backgroundColor.g,
                         backgroundColor.b, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
            drawFrame();
            glFinish();
        }
    }
    auto end = std::chrono::high_resolution_clock::now();
    auto duration =
            std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    std::cout << "render 100 frame take times: " << duration.count() / 10
              << " ms." << std::endl;

    // 500 frame
    start = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < 10; ++i) {
        for (int j = 0; j < 500; ++j) {
            mvp.model =
                    igm::rotate(igm::mat4(1.0f), igm::radians(360.0f) * j / 500,
                                igm::vec3(0.0f, 1.0f, 0.0f));
            glClearColor(backgroundColor.r, backgroundColor.g,
                         backgroundColor.b, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
            drawFrame();
            glFinish();
        }
    }
    end = std::chrono::high_resolution_clock::now();
    duration =
            std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    std::cout << "render 500 frame take times: " << duration.count() / 10
              << " ms." << std::endl;

    // 1000 frame
    start = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < 10; ++i) {
        for (int j = 0; j < 1000; ++j) {
            mvp.model = igm::rotate(igm::mat4(1.0f),
                                    igm::radians(360.0f) * j / 1000,
                                    igm::vec3(0.0f, 1.0f, 0.0f));
            glClearColor(backgroundColor.r, backgroundColor.g,
                         backgroundColor.b, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
            drawFrame();
            glFinish();
        }
    }
    end = std::chrono::high_resolution_clock::now();
    duration =
            std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    std::cout << "render 1000 frame take times: " << duration.count() / 10
              << " ms." << std::endl;
}

void OpenGLRenderer::clean() {
    //for (auto it = renderActors.begin(); it != renderActors.end(); it++) {
    //    delete *it;
    //}

    //for (auto it = axesActors.begin(); it != axesActors.end(); it++) {
    //    delete *it;
    //}

    //for (auto it = billboardTextActors.begin(); it != billboardTextActors.end();
    //     it++) {
    //    delete *it;
    //}
}

void OpenGLRenderer::resize(int width, int height, int pixelRatio) {
    SCR_WIDTH = width * pixelRatio;
    SCR_HEIGHT = height * pixelRatio;
    SCR_PIXELRATIO = pixelRatio;
}

void OpenGLRenderer::changeBackgroundColor(float red, float green, float blue) {
    backgroundColor = {red, green, blue};
    drawFrame();
}

void OpenGLRenderer::updateUniformData() {
    // update mvp matrix
    igm::mat4 translateToOrigin =
            igm::translate(igm::mat4(1.0f), -interactor.getFirstActorCenter());
    igm::mat4 translateBack =
            igm::translate(igm::mat4(1.0f), interactor.getFirstActorCenter());

    mvp.model = translateBack * modelRotate * translateToOrigin;
    mvp.normal = mvp.model.invert().transpose();
    auto proj = igm::perspective(igm::radians(45.0f),
                                 (float) SCR_WIDTH / (float) SCR_HEIGHT, 0.1f,
                                 10000.0f);
    mvp.mvp = proj * camera.GetViewMatrix() * mvp.model;

    // update other ubo
    ubo.viewPos = camera.GetCamaraPos();
}

void OpenGLRenderer::updateUniformBuffer() {
    // update mvp matrix
    glBindBuffer(GL_UNIFORM_BUFFER, mvpBlock);
    glBufferData(GL_UNIFORM_BUFFER, sizeof(MVPMatrix), &mvp, GL_STATIC_DRAW);
    glBindBuffer(GL_UNIFORM_BUFFER, 0);

    // update other ubo
    glBindBuffer(GL_UNIFORM_BUFFER, uboBlock);
    glBufferData(GL_UNIFORM_BUFFER, sizeof(UniformBufferObject), &ubo,
                 GL_STATIC_DRAW);
    glBindBuffer(GL_UNIFORM_BUFFER, 0);

    // update wireframe mvp matrix
    wireframeShader.bind();
    QMatrix4x4 wireframeMVP{
            mvp.mvp[0][0], mvp.mvp[1][0], mvp.mvp[2][0], mvp.mvp[3][0],
            mvp.mvp[0][1], mvp.mvp[1][1], mvp.mvp[2][1], mvp.mvp[3][1],
            mvp.mvp[0][2], mvp.mvp[1][2], mvp.mvp[2][2], mvp.mvp[3][2],
            mvp.mvp[0][3], mvp.mvp[1][3], mvp.mvp[2][3], mvp.mvp[3][3],
    };
    wireframeShader.setUniformValue("mvp", wireframeMVP);
}

void OpenGLRenderer::drawFrame() {
    // update ubo data in CPU
    updateUniformData();

    // draw render actor
    drawActors();
    occlusionQueryActors();

    // draw axes actor
    drawAxes();

    //auto start = std::chrono::high_resolution_clock::now();
    //glFinish();
    //auto end = std::chrono::high_resolution_clock::now();
    //auto duration =
    //        std::chrono::duration_cast<std::chrono::microseconds>(end - start);
    //std::cout << "render one frame take times: " << duration.count() << " us."
    //          << std::endl;
}

void OpenGLRenderer::drawActors() { // darw actors
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);
    glViewport(0, 0, SCR_WIDTH, SCR_HEIGHT);
    for (auto& actor: renderActors) {
        if (!actor->getVisibility()) continue;
        // update uniform buffer
        if (actor->getDrawColor()) {
            ubo.useColor = true;
        } else {
            ubo.useColor = false;
        }
        updateUniformBuffer();
        actor->setUniformColorLocation(
                pointsAndLinesShader.uniformLocation("inputColor"));
        // draw given type
        if (actor->getDrawMode() & iGameRenderer::DrawMode::DRAW_POINT) {
            pointsAndLinesShader.bind();
            glPointSize(8.0f);
            actor->drawPoints();
            pointsAndLinesShader.release();
        }
        if (actor->getDrawMode() & iGameRenderer::DrawMode::DRAW_LINE) {
            pointsAndLinesShader.bind();
            glLineWidth(1.0f);
            glDepthRange(0, 0.99998);
            actor->drawLines();
            glDepthRange(0, 1);
            pointsAndLinesShader.release();
        }
        if (actor->getDrawMode() & iGameRenderer::DrawMode::DRAW_TRIANGLE) {
            patchShader.bind();
            glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
            actor->drawTriangles();
            patchShader.release();
        }
        if (actor->getDrawMode() & iGameRenderer::DrawMode::DRAW_WIREFRAME) {
            wireframeShader.bind();
            glDepthFunc(GL_LEQUAL);
            glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
            actor->drawTriangles();
            wireframeShader.release();
        }
    }
}
void OpenGLRenderer::occlusionQueryActors() {
    glDepthFunc(GL_LESS);
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    for (auto& actor: renderActors) {
        if (!actor->getVisibility()) continue;
        cullingShader.bind();
        actor->occlusionCulling();
        cullingShader.release();
    }
}

void OpenGLRenderer::drawAxes() {
    glClear(GL_DEPTH_BUFFER_BIT);
    QMatrix4x4 model{
            modelRotate[0][0], modelRotate[1][0], modelRotate[2][0],
            modelRotate[3][0], modelRotate[0][1], modelRotate[1][1],
            modelRotate[2][1], modelRotate[3][1], modelRotate[0][2],
            modelRotate[1][2], modelRotate[2][2], modelRotate[3][2],
            modelRotate[0][3], modelRotate[1][3], modelRotate[2][3],
            modelRotate[3][3],
    };
    QMatrix4x4 view;
    QVector3D cameraPosition{0.0f, 0.0f, 3.5f};
    view.setToIdentity();
    view.lookAt(cameraPosition, QVector3D{0.0f, 0.0f, 0.0f},
                QVector3D{0.0f, 1.0f, 0.0f});


    axesShader.bind();
    axesShader.setUniformValue("model", model);

    for (auto& actor: axesActors) {
        if (!actor->getVisibility()) continue;
        actor->draw();
    }
    axesShader.release();


    //1
    //    view *= model;
    //    QMatrix4x4 view_INV = view.inverted();
    //    cameraPosition = QVector3D(view_INV(0, 3), view_INV(1, 3), view_INV(2, 3));
    //    QVector3D labelPosition = QVector3D(0.8, 0, 0.12);
    //    QVector3D toCamera = (cameraPosition - labelPosition).normalized();
    //    QVector3D up = QVector3D(0, 1, 0);
    //    // 确保向量正交化的稳健性
    //    if (fabs(QVector3D::dotProduct(toCamera, up)) > 0.999) {
    //        // 如果几乎平行，尝试使用一个不同的上方向
    //        up = QVector3D(1, 0, 0);  // 使用X轴作为备用上方向
    //    }
    //    QVector3D right = QVector3D::crossProduct(up, toCamera).normalized();
    //    QVector3D adjustedUp = QVector3D::crossProduct(toCamera, right).normalized();
    //    QMatrix4x4 modelMatrix;
    //    modelMatrix.setToIdentity();
    //    modelMatrix.translate(labelPosition);
    //    modelMatrix.setColumn(0, QVector4D(right, 0));
    //    modelMatrix.setColumn(1, QVector4D(adjustedUp, 0));
    //    // 朝向摄像机的向量是向量投影的反向
    //    modelMatrix.setColumn(2, QVector4D(toCamera, 0));
    //
    //    fontTextureShader.bind();
    //    fontTextureShader.setUniformValue("model", modelMatrix);
    //    fontTextureShader.setUniformValue("view", view);

    fontTextureShader.bind();
    QMatrix4x4 projection;
    projection.setToIdentity();
    projection.perspective(45.0f, 1.0f, 0.1f, 100.0f);

    fontTextureShader.setUniformValue("model", model);
    for (auto& billboardTextActor: billboardTextActors) {
        if (!billboardTextActor->getVisibility()) continue;
        billboardTextActor->update(projection * view * model, {0, 0, 200, 200});
        //        billboardTextActor->update(projection * view * model, {0, 0, SCR_WIDTH, SCR_HEIGHT});
        billboardTextActor->draw();
    }
    fontTextureShader.release();
}

} // namespace iGameRenderer
