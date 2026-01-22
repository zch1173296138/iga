//
// Created by m_ky on 2024/4/20.
//

#include "iGameRendererBase.h"
#include "iGameRendererActor.h"

namespace iGameRenderer
{
RendererBase::RendererBase() {}

Actor* RendererBase::addActor(const VertexInputStateInfo& vertexInputInfo,
                              bool visibility, bool useColor) {
    auto act = std::make_unique<Actor>(visibility);
    act->setRenderData(vertexInputInfo);
    act->setUseColor(useColor);
    renderActors.push_back(std::move(act));
    if (visibility) {
        visibleActorCount++;
        if (visibleActorCount == 1) {
            resetCameraPosition(renderActors.back().get());
        }
    }
    return renderActors.back().get();
}

void RendererBase::removeActor(int index) {
    if (index >= renderActors.size()) {
        std::cout << "remove RenderObject Error \n";
        return;
    }

    auto it = renderActors.begin() + index;
    if ((*it)->getVisibility()) { visibleActorCount--; }
    renderActors.erase(it);
}

int RendererBase::addPointSet(int actorIndex,
                              PointInputStateInfo pointInputInfo) {
    if (actorIndex >= renderActors.size()) {
        std::cout << "Actor index " << actorIndex << " is invalid!\n";
        return -1;
    }
    auto it = renderActors.begin() + actorIndex;

    return (*it)->addPointObject(pointInputInfo);
}
int RendererBase::addLineSet(int actorIndex, LineInputStateInfo lineInputInfo) {
    if (actorIndex >= renderActors.size()) {
        std::cout << "Actor index " << actorIndex << " is invalid!\n";
        return -1;
    }
    auto it = renderActors.begin() + actorIndex;

    return (*it)->addLineObject(lineInputInfo);
}
int RendererBase::addTriangleSet(int actorIndex,
                                 TriangleInputStateInfo triangleInputInfo) {
    if (actorIndex >= renderActors.size()) {
        std::cout << "Actor index " << actorIndex << " is invalid!\n";
        return -1;
    }
    auto it = renderActors.begin() + actorIndex;

    return (*it)->addTriangleObject(triangleInputInfo);
}
bool RendererBase::removePointSet(int actorIndex, int pointSetIndex) {
    if (actorIndex >= renderActors.size()) {
        std::cout << "Actor index " << actorIndex << " is invalid!\n";
        return false;
    }
    auto it = renderActors.begin() + actorIndex;

    if ((*it)->removePointObject(pointSetIndex)) {
        return true;
    } else {
        std::cout << "The Point-Set with index " << pointSetIndex
                  << " was not found in the actor " << actorIndex << std::endl;
        return false;
    }
}
bool RendererBase::removeLineSet(int actorIndex, int lineSetIndex) {
    if (actorIndex >= renderActors.size()) {
        std::cout << "Actor index " << actorIndex << " is invalid!\n";
        return false;
    }
    auto it = renderActors.begin() + actorIndex;

    if ((*it)->removeLineObject(lineSetIndex)) {
        return true;
    } else {
        std::cout << "The Line-Set with index " << lineSetIndex
                  << " was not found in the actor " << actorIndex << std::endl;
        return false;
    }
}
bool RendererBase::removeTriangleSet(int actorIndex, int triangleSetIndex) {
    if (actorIndex >= renderActors.size()) {
        std::cout << "Actor index " << actorIndex << " is invalid!\n";
        return false;
    }
    auto it = renderActors.begin() + actorIndex;

    if ((*it)->removeTriangleObject(triangleSetIndex)) {
        return true;
    } else {
        std::cout << "The Triangle-Set with index " << triangleSetIndex
                  << " was not found in the actor " << actorIndex << std::endl;
        return false;
    }
}

void RendererBase::updateActorData(
        int idx, const VertexInputStateInfo& vertexInputInfo) {
    if (idx >= renderActors.size()) {
        std::cout << "updateActorData Error \n";
        return;
    }
    if (vertexInputInfo.pointInfo.has_value()) {
        renderActors[idx]->updateRenderPointData(
                vertexInputInfo.pointInfo.value());
    }
    if (vertexInputInfo.lineInfo.has_value()) {
        renderActors[idx]->updateRenderLineData(
                vertexInputInfo.lineInfo.value());
    }
    if (vertexInputInfo.triangleInfo.has_value()) {
        renderActors[idx]->updateRenderFaceData(
                vertexInputInfo.triangleInfo.value());
        if (!vertexInputInfo.pointInfo.has_value() &&
            vertexInputInfo.triangleInfo->colors) {
            PointInputStateInfo pointInfo{};
            pointInfo.dataType = DataType::POSITION_ARRAY;
            pointInfo.positionSize = vertexInputInfo.triangleInfo->positionSize;
            pointInfo.colors = vertexInputInfo.triangleInfo->colors;
            renderActors[idx]->updateRenderPointData(pointInfo);
        }
    }
}

void RendererBase::changeActorVisible(int idx, bool visibility) {
    if (idx >= renderActors.size()) {
        std::cout << "change RenderObject Visible Error \n";
        return;
    }

    renderActors[idx]->setVisibility(visibility);

    if (visibility) {
        visibleActorCount++;
        if (visibleActorCount == 1) {
            resetCameraPosition(renderActors[idx].get());
        }
    } else {
        visibleActorCount--;
        if (visibleActorCount == 1) {
            for (int i = 0; i < renderActors.size(); ++i) {
                if (renderActors[i]->getVisibility()) {
                    resetCameraMoveSpeed(renderActors[i].get());
                }
            }
        }
    }
}

void RendererBase::resetCameraMoveSpeed(const iGameRenderer::Actor* act) {
    auto center = act->getActorCenter();
    auto radius = act->getActorRadius();
    interactor.resetCameraMoveSpeed(center, radius);
}

void RendererBase::resetCameraPosition(const iGameRenderer::Actor* act) {
    auto center = act->getActorCenter();
    auto radius = act->getActorRadius();
    interactor.setFirstActor(center, radius);
}

void RendererBase::changeActorColorMode(int index, bool useColor) {
    renderActors[index]->setUseColor(useColor);
}

void RendererBase::changeActorDrawMode(int idx, uint32_t drawMode) {
    if (idx >= renderActors.size()) {
        std::cout << "change RenderObject Draw Mode Error \n";
        return;
    }

    renderActors[idx]->setDrawMode(drawMode);
}

AxesActor* RendererBase::addAxesActor(int x, int y, bool visibility) {
    auto axesActor =
            std::make_unique<iGameRenderer::AxesActor>(x, y, visibility);
    axesActors.push_back(std::move(axesActor));
    return axesActors.back().get();
}

void RendererBase::changeAxesActorVisible(int idx, bool visibility) {
    if (idx >= axesActors.size()) {
        std::cout << "change RenderObject Visible Error \n";
        return;
    }

    axesActors[idx]->setVisibility(visibility);
}

void RendererBase::removeAxesActor(int index) {
    if (index >= axesActors.size()) {
        std::cout << "remove AxesObject Error \n";
        return;
    }

    auto it = axesActors.begin() + index;
    axesActors.erase(it);
}

billboardTextActor* RendererBase::addBillboardTextActor(int x, int y,
                                                        bool visibility) {
    auto billboardTextActor =
            std::make_unique<iGameRenderer::billboardTextActor>(x, y,
                                                                visibility);
    billboardTextActors.push_back(std::move(billboardTextActor));
    return billboardTextActors.back().get();
}

void RendererBase::changeBillboardTextActorVisible(int idx, bool visibility) {
    if (idx >= billboardTextActors.size()) {
        std::cout << "change RenderObject Visible Error \n";
        return;
    }

    billboardTextActors[idx]->setVisibility(visibility);
}

void RendererBase::removeBillboardTextActor(int index) {
    if (index >= billboardTextActors.size()) {
        std::cout << "remove AxesObject Error \n";
        return;
    }

    auto it = billboardTextActors.begin() + index;
    billboardTextActors.erase(it);
}

void RendererBase::lookAtPositiveX() {
    modelRotate = igm::rotate(igm::mat4(1.0f), igm::radians(90.0f),
                              igm::vec3{0.0f, 0.0f, 1.0f});
    modelRotate = igm::rotate(modelRotate, igm::radians(90.0f),
                              igm::vec3{0.0f, 1.0f, 0.0f});
}
void RendererBase::lookAtNegativeX() {
    modelRotate = igm::rotate(igm::mat4(1.0f), igm::radians(-90.0f),
                              igm::vec3{0.0f, 1.0f, 0.0f});
    modelRotate = igm::rotate(modelRotate, igm::radians(-90.0f),
                              igm::vec3{1.0f, 0.0f, 0.0f});
}
void RendererBase::lookAtPositiveY() {
    modelRotate = igm::rotate(igm::mat4(1.0f), igm::radians(-90.0f),
                              igm::vec3{1.0f, 0.0f, 0.0f});
}
void RendererBase::lookAtNegativeY() {
    modelRotate = igm::rotate(igm::mat4(1.0f), igm::radians(180.0f),
                              igm::vec3{0.0f, 1.0f, 0.0f});
    modelRotate = igm::rotate(modelRotate, igm::radians(-90.0f),
                              igm::vec3{1.0f, 0.0f, 0.0f});
}
void RendererBase::lookAtPositiveZ() {
    modelRotate = igm::rotate(igm::mat4(1.0f), igm::radians(180.0f),
                              igm::vec3{0.0f, 1.0f, 0.0f});
}
void RendererBase::lookAtNegativeZ() { modelRotate = igm::mat4(1.0f); }
void RendererBase::rotateNinetyClockwise() {
    modelRotate = igm::rotate(igm::mat4(1.0f), igm::radians(-90.0f),
                              igm::vec3{0.0f, 0.0f, 1.0f}) *
                  modelRotate;
}
void RendererBase::rotateNinetyCounterClockwise() {
    modelRotate = igm::rotate(igm::mat4(1.0f), igm::radians(90.0f),
                              igm::vec3{0.0f, 0.0f, 1.0f}) *
                  modelRotate;
}

void RendererBase::processMousePress(int _eventX, int _eventY,
                                     iGameRenderer::MouseButton _mouseMode) {
    interactor.mousePressEvent(_eventX, _eventY, _mouseMode);
}
void RendererBase::processMouseMovement(int _eventX, int _eventY) {
    interactor.mouseMoveEvent(_eventX, _eventY);
}
void RendererBase::processMouseRelease(int _eventX, int _eventY) {
    interactor.mouseReleaseEvent(_eventX, _eventY);
}
void RendererBase::processMouseScroll(double delta) {
    interactor.wheelEvent(delta);
}
void RendererBase::setDrawMode(uint32_t drawMode) {
    for (auto& actor: this->renderActors) { actor->setDrawMode(drawMode); }
}
void RendererBase::setDrawMode(int actorIndex, uint32_t drawMode) {
    if (actorIndex >= this->renderActors.size()) return;
    this->renderActors[actorIndex]->setDrawMode(drawMode);
}
} // namespace iGameRenderer
