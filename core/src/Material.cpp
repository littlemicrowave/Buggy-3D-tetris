#include "../include/Material.h"

Material::Material() : 
	Ambient(.1f, .1f, .1f, 1.f), 
	Diffuse(1.f, 1.f, 1.f, 1.f), 
	Specular(1.f, 1.f, 1.f, 1.f), 
	Emissive(0.f, 0.f, 0.f, 0.f),
	BaseColor(0.f, 0.f, 0.f, 0.f),
	SpecularPower(50.0f)
{
}

void Material::SetToProgram(GLuint program) const
{
	OpenGLRenderer::SetUniformVec4(program, "baseColor", BaseColor);
	OpenGLRenderer::SetUniformVec4(program, "materialAmbient", Ambient);
	OpenGLRenderer::SetUniformVec4(program, "materialDiffuse", Diffuse);
	OpenGLRenderer::SetUniformVec4(program, "materialSpecular", Specular);
	OpenGLRenderer::SetUniformVec4(program, "materialEmissive", Emissive);
	OpenGLRenderer::SetUniformFloat(program, "specularPower", SpecularPower);
}
