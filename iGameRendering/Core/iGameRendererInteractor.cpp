//
// Created by m_ky on 2024/5/6.
//

#include "iGameRendererInteractor.h"

namespace iGameRenderer
{
Interactor::Interactor() {
    mouseMode = NoButton;
    oldPoint2D = {0.0f, 0.0f};
}

void Interactor::mousePressEvent(int _eventX, int _eventY,
                                 iGameRenderer::MouseButton _mouseMode) {
    oldPoint2D = {float(_eventX), (float) _eventY};
    mouseMode = _mouseMode;
}

void Interactor::mouseMoveEvent(int _eventX, int _eventY) {
    newPoint2D = {(float) _eventX, (float) _eventY};
    switch (this->editMode) {
        case iGameRenderer::MODELVIEW:
            if (oldPoint2D == newPoint2D) {
                return;
            } else {
                if (mouseMode & iGameRenderer::LeftButton) { modelRotation(); }
                if (mouseMode & iGameRenderer::RightButton) {
                    viewTranslation();
                }
            }
            oldPoint2D = newPoint2D;
            break;
        case iGameRenderer::PICKITEM:
            break;
        default:
            break;
    }
}

void Interactor::mouseReleaseEvent(int _eventX, int _eventY) {
    mouseMode = NoButton;
    switch (this->editMode) {
        case iGameRenderer::EditMode::MODELVIEW:
            break;
        case iGameRenderer::EditMode::PICKITEM: {
            float _width = (float) *width / *devicePixelRatio;
            float _height = (float) *height / *devicePixelRatio;
            newPoint2D = {(float) _eventX, (float) _eventY};
            if ((newPoint2D - oldPoint2D).length() < 10) {
                float x = 1.0 * (oldPoint2D[0] * 2 - _width) / (_width * 1.0);
                float y =
                        -1.0 * (oldPoint2D[1] * 2 - _height) / (_height * 1.0);
                updatePickRay(x, y);
                this->isFramePick = false;
            } else {
                // need scale to [-1,1]
                float x1 = 1.0 * (oldPoint2D[0] * 2 - _width) / (_width * 1.0);
                float y1 =
                        -1.0 * (oldPoint2D[1] * 2 - _height) / (_height * 1.0);
                float x2 = 1.0 * (newPoint2D[0] * 2 - _width) / (_width * 1.0);
                float y2 =
                        -1.0 * (newPoint2D[1] * 2 - _height) / (_height * 1.0);
                // x1,y1,leat top,x2,y2,right buttom
                if (x1 > x2) std::swap(x1, x2);
                if (y1 < y2) std::swap(y1, y2);
                getFramePlane(x1, y1, x2, y2);
                this->isFramePick = true;
            }
        } break;
        default:
            break;
    }
}
void Interactor::getFramePlane(float x1, float y1, float x2, float y2) {

    igm::vec3 leftTopPoint =
            get3DPointFromWorldAxes(igm::vec4(x1, y1, -0.9, 1.0));
    igm::vec3 leftButtomPoint =
            get3DPointFromWorldAxes(igm::vec4(x1, y2, -0.9, 1.0));
    igm::vec3 rightTopPoint =
            get3DPointFromWorldAxes(igm::vec4(x2, y1, -0.9, 1.0));
    igm::vec3 rightButtomPoint =
            get3DPointFromWorldAxes(igm::vec4(x2, y2, -0.9, 1.0));
    // the inter point need to be select thinked.
    igm::vec3 leftTopInterPoint =
            get3DPointFromWorldAxes(igm::vec4(x1, y1, 1.0, 1.0));
    igm::vec3 rightButtomInterPoint =
            get3DPointFromWorldAxes(igm::vec4(x2, y2, 1.0, 1.0));

    igm::vec3 normal = (leftButtomPoint - leftTopPoint)
                               .cross(leftTopInterPoint - leftTopPoint);
    igm::vec4 leftPlane(normal[0], normal[1], normal[2],
                        -normal.dot(leftTopPoint));
    normal = (leftTopInterPoint - leftTopPoint)
                     .cross(rightTopPoint - leftTopPoint);
    igm::vec4 topPlane(normal[0], normal[1], normal[2],
                       -normal.dot(leftTopPoint));
    normal = (rightTopPoint - rightButtomPoint)
                     .cross(rightButtomInterPoint - rightButtomPoint);
    igm::vec4 rightPlane(normal[0], normal[1], normal[2],
                         -normal.dot(rightButtomPoint));
    normal = (rightButtomInterPoint - rightButtomPoint)
                     .cross(leftButtomPoint - rightButtomPoint);
    igm::vec4 butttomPlane(normal[0], normal[1], normal[2],
                           -normal.dot(rightButtomPoint));
    // std::cout << leftTopPoint[0] << ' ' << leftTopPoint[1] << ' ' <<
    // leftTopPoint[2] << '\n'; std::cout << rightTopPoint[0] << ' ' <<
    // rightTopPoint[1] << ' ' << rightTopPoint[2] << '\n'; std::cout <<
    // rightButtomPoint[0] << ' ' << rightButtomPoint[1] << ' ' <<
    // rightButtomPoint[2] << '\n'; std::cout << leftButtomPoint[0] << ' ' <<
    // leftButtomPoint[1] << ' ' << leftButtomPoint[2] << '\n'; std::cout <<
    // leftPlane[0] << ' ' << leftPlane[1] << ' ' << leftPlane[2] << ' ' <<
    // leftPlane[3] << '\n'; std::cout << topPlane[0] << ' ' << topPlane[1] << ' '
    // << topPlane[2] << ' ' << topPlane[3] << '\n'; std::cout << rightPlane[0] <<
    // ' ' << rightPlane[1] << ' ' << rightPlane[2] << ' ' << rightPlane[3] <<
    // '\n'; std::cout << butttomPlane[0] << ' ' << butttomPlane[1] << ' ' <<
    // butttomPlane[2] << ' ' << butttomPlane[3] << '\n';
    this->plane[0] = leftPlane;
    this->plane[1] = topPlane;
    this->plane[2] = rightPlane;
    this->plane[3] = butttomPlane;
    this->planeSize = 4;
}
igm::vec3 Interactor::get3DPointFromWorldAxes(igm::vec4 point) {
    igm::vec4 tpoint = this->mvp->mvp.invert() * point;
    return igm::vec3(tpoint[0] / tpoint[3], tpoint[1] / tpoint[3],
                     tpoint[2] / tpoint[3]);
}
void Interactor::updatePickRay(float x, float y) {
    igm::vec4 point(x, y, -0.9, 1.0);
    igm::vec4 pointEnd(x, y, 1.0, 1.0);
    igm::vec4 tpoint = this->mvp->mvp.invert() * point;
    igm::vec4 tpointEnd = this->mvp->mvp.invert() * pointEnd;
    igm::vec3 point1(tpoint[0] / tpoint[3], tpoint[1] / tpoint[3],
                     tpoint[2] / tpoint[3]);
    igm::vec3 point2(tpointEnd[0] / tpointEnd[3], tpointEnd[1] / tpointEnd[3],
                     tpointEnd[2] / tpointEnd[3]);
    this->rayStartPoint = point1;
    //我不知道为什么point2反而会在屏幕外面，就算-1.0改成100.0也没用
    this->rayDir = (point2 - point1).normalized();
}
void Interactor::wheelEvent(double delta) {
    float wheelMoveDirection = 0.0f;
    if (delta == 0) {
        std::cout << "The wheel movement given to the interactor is 0"
                  << std::endl;
    } else if (delta > 0.0) {
        wheelMoveDirection = 1.0f;
    } else {
        wheelMoveDirection = -1.0f;
    }
    camera->moveZ(static_cast<float>(-wheelMoveDirection * firstActorRadius *
                                     cameraScaleSpeed));
    updateCameraMoveSpeed(firstActorCenter, firstActorRadius);
}

void Interactor::modelRotation() {
    igm::vec3 oldPoint3D, newPoint3D;
    MapToSphere(oldPoint3D, newPoint3D);

    igm::vec3 axis = igm::cross(oldPoint3D, newPoint3D); // corss product
    if (axis.length() < 1e-7) {
        axis = igm::vec3(1.0f, 0.0f, 0.0f);
    } else {
        axis.normalize();
    }
    // find the amount of rotation
    igm::vec3 d = oldPoint3D - newPoint3D;
    const double trackballradius = 0.6;
    double t = 0.5 * d.length() / trackballradius;
    if (t < -1.0) t = -1.0;
    else if (t > 1.0)
        t = 1.0;
    double phi = 2.0 * asin(t);
    double angle = phi * 180.0 / IGM_PI;

    igm::mat4 rotateMatrix =
            igm::rotate(igm::mat4(1.0f), igm::radians(angle), axis);
    *modelRotate = rotateMatrix * (*modelRotate);
}

void Interactor::viewTranslation() {
    auto offset = newPoint2D - oldPoint2D;
    camera->moveXY(-offset.x * cameraMoveSpeed, offset.y * cameraMoveSpeed);
}

void Interactor::MapToSphere(igm::vec3& old_v3D, igm::vec3& new_v3D) {
    // use the screen coordinates of the first actor for rotation calculation
    igm::mat4 translateToOrigin =
            igm::translate(igm::mat4(1.0f), -firstActorCenter);
    igm::mat4 translateBack = igm::translate(igm::mat4(1.0f), firstActorCenter);
    igm::mat4 model = translateBack * (*modelRotate) * translateToOrigin;
    igm::mat4 view = camera->GetViewMatrix();
    igm::mat4 proj =
            igm::perspective(igm::radians(45.0f),
                             (float) *width / (float) *height, 0.1f, 1000.0f);

    auto p1 = igm::vec4{firstActorCenter, 1.0f};
    auto p1_mvp = (proj * view * model * p1);
    p1_mvp /= p1_mvp.w;

    int width = ((*this->width) / (*this->devicePixelRatio));
    int height = ((*this->height) / (*this->devicePixelRatio));

    const double trackballradius = 0.6;
    const double rsqr = trackballradius * trackballradius;

    // calculate old hit sphere point3D
    double oldX = (2.0 * oldPoint2D.x - width) / width - p1_mvp.x;
    double oldY = -(2.0 * oldPoint2D.y - height) / height - p1_mvp.y;
    double old_x2y2 = oldX * oldX + oldY * oldY;

    old_v3D[0] = oldX;
    old_v3D[1] = oldY;
    if (old_x2y2 < 0.5 * rsqr) {
        old_v3D[2] = sqrt(rsqr - old_x2y2);
    } else {
        old_v3D[2] = 0.5 * rsqr / sqrt(old_x2y2);
    }

    // calculate new hit sphere point3D
    double newX = (2.0 * newPoint2D.x - width) / width - p1_mvp.x;
    double newY = -(2.0 * newPoint2D.y - height) / height - p1_mvp.y;
    double new_x2y2 = newX * newX + newY * newY;

    new_v3D[0] = newX;
    new_v3D[1] = newY;
    if (new_x2y2 < 0.5 * rsqr) {
        new_v3D[2] = sqrt(rsqr - new_x2y2);
    } else {
        new_v3D[2] = 0.5 * rsqr / sqrt(new_x2y2);
    }
}

void Interactor::resetCameraMoveSpeed(const igm::vec3& center,
                                      const float& radius) {
    updateCameraMoveSpeed(center, radius);
}

void Interactor::setFirstActor(const igm::vec3& center, const float& radius) {
    // update camera position and the view matrix
    camera->SetCamaraPos(center.x, center.y, center.z + 2.0f * radius);
    firstActorCenter = center;
    firstActorRadius = radius;
    updateCameraMoveSpeed(center, radius);
}

void Interactor::updateCameraMoveSpeed(const igm::vec3& center,
                                       const float& radius) {
    // use first actor to update move speed
    igm::mat4 view = camera->GetViewMatrix();
    igm::mat4 proj =
            igm::perspective(igm::radians(45.0f),
                             (float) *width / (float) *height, 0.1f, 1000.0f);

    // update camera movement speed to adapt to pan
    auto p1 = igm::vec4{center, 1.0f};
    auto p2 = igm::vec4{center + camera->GetCamaraUp().normalize() * radius,
                        1.0f};
    auto p1_mvp = (proj * view * p1);
    p1_mvp /= p1_mvp.w;
    auto p2_mvp = (proj * view * p2);
    p2_mvp /= p2_mvp.w;

    auto acturalPixel =
            (igm::vec2{p1_mvp.x - p2_mvp.x, p1_mvp.y - p2_mvp.y}.length() *
             static_cast<float>(*height) / 2.0f /
             static_cast<float>(*devicePixelRatio));
    cameraMoveSpeed = radius / acturalPixel;
}
} // namespace iGameRenderer
