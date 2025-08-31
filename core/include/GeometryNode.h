#pragma once

#include "../include/Node.h"
//forward declarations could be also included
class Geometry;
struct Material;
using namespace std;

class GeometryNode : public Node
{
public:

	GeometryNode(const shared_ptr<Geometry>& _geometry, const shared_ptr<Material>& _material) : geometry(_geometry), material(_material)
	{
		textures = { 0, 0, 0, 0 };
		textureWrapModes = { GL_CLAMP_TO_EDGE, GL_CLAMP_TO_EDGE, GL_CLAMP_TO_EDGE, GL_CLAMP_TO_EDGE };
	}

	void Render(Renderer& renderer, GLuint program) override;
	void SetGeometry(const shared_ptr<Geometry>& _geometry) { geometry = _geometry; }
	void SetMaterial(const shared_ptr<Material>& _material) { material = _material; }
	void SetTexture(GLuint slot, GLuint texture) { textures[slot] = texture; }
	void SetTextures(const array<GLuint, 4>& _textures) { textures = _textures; }
	void SetTextureWrapMode(GLuint slot, GLuint mode) { textureWrapModes[slot] = mode; }
	void SetTexturesWrapModes(const array<GLint, 4>& _modes) { textureWrapModes = _modes; }

protected:
	shared_ptr<Geometry> geometry;
	shared_ptr<Material> material;
	array<GLuint, 4> textures;
	array<GLint, 4> textureWrapModes;
};