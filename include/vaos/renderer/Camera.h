#ifndef VAOSRENDERER_CAMERA_H
#define VAOSRENDERER_CAMERA_H

#include "vaos/numerics/Matrix.h"

class Camera
{
private:
  vaos::numerics::Vector3<float> cameraRight, cameraUp;
  vaos::numerics::Vector3<float> cameraBackward = {1, 0, 0};

  vaos::numerics::Vector3<float> worldUp = {0, 1, 0};

public:
  vaos::numerics::Vector3<float> cameraPos;

  vaos::numerics::Matrix4f lookAtMatrix;

  Camera(const vaos::numerics::Vector3<double>& cameraPos)
    : cameraPos(cameraPos)
  {
  }

  /// @author Corvaos
  /// @param targetPosition The position for the camera to look at
  void lookAt(const vaos::numerics::Vector3<double>& targetPosition)
  {
    cameraBackward = (cameraPos - targetPosition).normalize();
  }

  /// @author Corvaos
  /// @warning This is automatically used by the window class. You probably shouldn't be calling this unless you know what you're doing.
  void calcLookAtMatrix()
  {
    cameraRight = worldUp.cross(cameraBackward).normalize();
    cameraUp = cameraBackward.cross(cameraRight).normalize();

    vaos::numerics::Matrix4f view;
    view.valueAt(0, 0) = cameraRight.x;
    view.valueAt(0, 1) = cameraRight.y;
    view.valueAt(0, 2) = cameraRight.z;

    view.valueAt(1, 0) = cameraUp.x;
    view.valueAt(1, 1) = cameraUp.y;
    view.valueAt(1, 2) = cameraUp.z;

    view.valueAt(2, 0) = cameraBackward.x;
    view.valueAt(2, 1) = cameraBackward.y;
    view.valueAt(2, 2) = cameraBackward.z;

    view.valueAt(0, 3) = -cameraRight.dot(cameraPos);
    view.valueAt(1, 3) = -cameraUp.dot(cameraPos);
    view.valueAt(2, 3) = -cameraBackward.dot(cameraPos);

    lookAtMatrix = view;
  }
};

#endif //VAOSRENDERER_CAMERA_H
