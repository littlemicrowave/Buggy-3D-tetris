#pragma once

#include "IRenderer.h"
#include "IApplication.h"

#include <gl/GL.h>
//header for newer opengl functions
#include "./GL/glext.h"
#include "./GL/myGL.h"

class OpenGLRenderer : public Renderer
{
public:
	OpenGLRenderer();
	~OpenGLRenderer();
	bool Create() override;
	void Flip() override; //Flip frame buffers;
	void Clear(float r, float g, float b, float a, float depth = 1.0f, int32_t stencil = 0) override; //Clear buffers
	void SetViewport(const glm::ivec4& area) override; //area of the screen used as a viewport
	/*
	 * SetTexture
	 * @param program
	 * @param texture handle
	 * @param slot index of the texture slot
	 * @param uniformName name of the uniform in shader
	 * @return true if uniform is found and set
	 */
	bool SetTexture(uint32_t program, uint32_t texture, unsigned char slot, const char* uniformName) override;
	static inline bool SetUniformMatrix4(GLuint program, const char* name, const glm::mat4& m) 
	{
		const GLint location = glGetUniformLocation(program, name);
		if (location != -1)
			glUniformMatrix4fv(location, 1, GL_FALSE, &m[0][0]);
		return location != -1;
	}

	static inline bool SetUniformMatrix3(GLuint program, const char* name, const glm::mat3& m)
	{
		const GLint location = glGetUniformLocation(program, name);
		if (location != -1)
			glUniformMatrix3fv(location, 1, GL_FALSE, &m[0][0]);
		return location != -1;
	}

	static inline bool SetUniformFloat(GLuint program, const char* name, float v)
	{
		const GLint location = glGetUniformLocation(program, name);
		if (location != -1)
			glUniform1fv(location, 1, &v);
		return location != -1;
	}

	static inline bool SetUniformVec2(GLuint program, const char* name, const glm::vec2& v)
	{
		const GLint location = glGetUniformLocation(program, name);
		if (location != -1)
			glUniform2fv(location, 1, &v.x);
		return location != -1;
	}
	static inline bool SetUniformVec3(GLuint program, const char* name, const glm::vec3& v)
	{
		const GLint location = glGetUniformLocation(program, name);
		if (location != -1)
			glUniform3fv(location, 1, &v.x);
		return location != -1;
	}
	static inline bool SetUniformVec4(GLuint program, const char* name, const glm::vec4& v)
	{
		const GLint location = glGetUniformLocation(program, name);
		if (location != -1)
			glUniform4fv(location, 1, &v.x);
		return location != -1;
	}
	GLuint CreateTexture(const char* filename);
	GLuint CreateVertexShader(const char* sourceCode);
	GLuint CreateVertexShaderFromFile(const std::string_view& filename);
	GLuint CreateFragmentShader(const char* sourceCode);
	GLuint CreateFragmentShaderFromFile(const std::string_view& filename);
	GLuint CreateProgram(GLuint vertexShader, GLuint fragmentShader);

	void PrintShaderError(GLuint shader);
	void PrintProgramError(GLuint program);

private:
	/*
	 * InitFunctions
	 * static helper to get OpenGL function pointers after context has been created
	 */
	static bool InitFunctions();
	HDC DeviceContext;
	HGLRC ResourceContext;
	bool SetDefaultSettings();
};