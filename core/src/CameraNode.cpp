#include "../include/CameraNode.h"

void CameraNode::SetProjectionParams(float fov, float aspect, float nearplane, float farplane)
{
	ProjectionMat = glm::perspective(fov, aspect, nearplane, farplane);
	Fov = fov;
	Aspect = aspect;
	nearPlane = nearplane;
	farPlane = farplane;
}
