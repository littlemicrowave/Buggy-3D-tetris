#pragma once
// https://github.com/g-truc/glm
#include "../glm-master/glm/glm.hpp"
#include "../glm-master/glm/gtc/matrix_transform.hpp"
#include "../glm-master/glm/gtc/random.hpp"
#include <string_view>

class Renderer
{
public:
	Renderer() : ViewMatrix(1.0f), ProjectionMatrix(1.0f)
	{
	}

	//implementing Renderer as interface using virtual functions

	virtual bool Create() = 0;
	virtual void Flip() = 0; //Flip frame buffers;
	virtual void Clear(float r, float g, float b, float a, float depth = 1.0f, int32_t stencil = 0) = 0; //Clear buffers
	void Clear(const glm::vec4& color, float depth = 1.0f, int32_t stencil = 0)
	{
		Clear(color.r, color.g, color.b, color.a, depth, stencil);
	}
	virtual void SetViewport(const glm::ivec4& area) = 0;
	virtual bool SetTexture(uint32_t program, uint32_t texture, unsigned char slot, const char* uniformName) = 0;
	glm::mat4& GetViewMatrix() { return ViewMatrix; }
	glm::mat4& GetProjectionMatrix() { return ProjectionMatrix; }
	const glm::mat4& GetViewMatrix() const { return ViewMatrix; }
	const glm::mat4& GetProjectionMatrix() const { return ProjectionMatrix; }
	void SetViewMatrix(const glm::mat4& m) { ViewMatrix = m; }
	void SetProjectionMatrix(const glm::mat4& m) { ProjectionMatrix = m; }

protected:
	glm::mat4 ViewMatrix;
	glm::mat4 ProjectionMatrix;
};