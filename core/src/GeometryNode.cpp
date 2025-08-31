#include "../include/GeometryNode.h"
#include "../include/Geometry.h"
#include "../include/Material.h"
void GeometryNode::Render(Renderer& renderer, GLuint program)
{
	if (geometry)
	{
		geometry->SetAttribs(program);

		const glm::mat4 worldMatrix(GetWorldMatrix());
		OpenGLRenderer::SetUniformMatrix4(program, "modelMatrix", worldMatrix);

		const glm::mat4 mvp(renderer.GetProjectionMatrix() * renderer.GetViewMatrix() * worldMatrix);
		OpenGLRenderer::SetUniformMatrix4(program, "modelViewProjectionMatrix", mvp);
		if (material)
		{
			material->SetToProgram(program);
		}
		//set the textures

		char name[16] = "texture01";
		for (unsigned char slot = 0; slot < textures.size(); slot++)
		{
			GLuint texture = textures[slot];
			if (texture)
			{
				renderer.SetTexture(program, texture, slot, name);
				glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, textureWrapModes[slot]);
				glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, textureWrapModes[slot]);
			}
			name[8]++;
		}
		geometry->Draw(renderer);
	}
	Node::Render(renderer, program);
}
