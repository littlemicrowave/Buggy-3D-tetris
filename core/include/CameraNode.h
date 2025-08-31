#pragma once 
#include "../include/Node.h"

class CameraNode :public Node
{
public:
	CameraNode()
	{
		SetProjectionParams(glm::half_pi<float>(), 1.0f, 1.0f, 500.f);
	}

	CameraNode(float fov, float aspect, float nearplane, float farplane)
	{
		SetProjectionParams(fov, aspect, nearplane, farplane);
	}

	CameraNode(glm::vec4& params)
	{
		SetProjectionParams(params);
	}

	void Activate(Renderer& renderer)
	{
		renderer.SetProjectionMatrix(ProjectionMat);
		renderer.SetViewMatrix(GetViewMatrix());
	}

	void SetProjectionParams(float fov, float aspect, float nearplane, float farplane);
	inline void SetProjectionParams(const glm::vec4& params) {
		SetProjectionParams(params.x, params.y, params.z, params.w);
	}

	inline glm::vec4 GetProjectionParams() const
	{
		return glm::vec4(Fov, Aspect, nearPlane, farPlane);
	}

	inline void SetAspect(float aspect)
	{
		SetProjectionParams(Fov, aspect, nearPlane, farPlane);
	}

	inline void LookAt(const glm::vec3& from, const glm::vec3& at, const glm::vec3& up)
	{
		model = glm::inverse(glm::lookAt(from, at, up));
	}

	inline glm::mat4 GetViewMatrix() const { return glm::inverse(GetWorldMatrix()); }

	inline glm::mat4& ProjectionMatrix() { return ProjectionMat; }
	inline const glm::mat4& GetProjectionMatrix() { return ProjectionMat; } 
	inline void SetProjectionMatrix(const glm::mat4& m) { ProjectionMat = m; }

protected:
	glm::mat4 ProjectionMat;
	float Fov;
	float Aspect;
	float nearPlane;
	float farPlane;
};