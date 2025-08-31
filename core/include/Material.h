#pragma once 

#include "../include/OpenGLRenderer.h"

struct Material
{
	Material();
	void SetToProgram(GLuint program) const;

	glm::vec4 Ambient;
	glm::vec4 Diffuse;
	glm::vec4 Specular;
	glm::vec4 Emissive;
	glm::vec4 BaseColor;

	float SpecularPower;
};