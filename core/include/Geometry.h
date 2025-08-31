#pragma once

#include <vector>
#include "../include/OpenGLRenderer.h"
using namespace std;
class Geometry
{
public:
	struct VERTEX
	{
		VERTEX() : x(0.0f), y(0.0f), z(0.0f), tu(0.0f), tv(0.0f), nx(0.0f), ny(0.0f), nz(0.0f) {}
		VERTEX(float _x, float _y, float _z, float _tu, float _tv, float _nx, float _ny, float _nz) : x(_x), y(_y), z(_z), tu(_tu), tv(_tv), nz(_nz), ny(_ny), nx(_nx) {}
		VERTEX(const glm::vec3& pos, const glm::vec3& normal, float _tu, float _tv) : x(pos.x), y(pos.y), z(pos.z), tu(_tu), tv(_tv), nx(normal.x), ny(normal.x), nz(normal.z) {}
		static constexpr int32_t GetStride() { return (int32_t)sizeof(VERTEX); }
		float x, y, z; //vertex coordintaes
		float tu, tv; //texture coodrs
		float nx, ny, nz; //normal
	};
	Geometry();
	~Geometry();
	void Clear();
	void GenSphere(const glm::vec3& radius, const glm::vec3& offset = glm::vec3(0.0f, 0.0f, 0.0f), int rings = 24, int segments = 24);

	/**
	 * GenCube
	 * generate cube. Cube is a triangle list with index buffer
	 * @param size size of the cube
	 * @param offset offset of the vertices
	 */
	void GenCube(const glm::vec3& size, const glm::vec3& offset = glm::vec3(0.0f));

	/**
	 * GenQuad
	 * generate a front facing quad. Quad is a single triangle list, no indexing
	 * @param size size of the quad
	 * @param offset offset of the vertices
	 */
	void GenQuad(const glm::vec2& size, const glm::vec3& offset = glm::vec3(0.0f));
	void GenPlane(const glm::vec2& size, const glm::vec3& offset = glm::vec3(0.0f));
	/**
	 * GenTorus
	 * generate a torus (donut). Torus is a indexed triangle list
	 * @param segments number of segments in geometry
	 * @param radius radius of the torus
	 * @param fatness fatness of the torus
	 */
	void GenTorus(uint32_t segments, float radius, float fatness);

	/**
	 * GenKnot
	 * generate a trefoil knot. Knot is a indexed triangle list
	 * @param slices number of slices in geometry
	 * @param stacks number of stacks in geometry
	 * @param radius radius of the knot
	 */
	void GenKnot(uint32_t slices, uint32_t stacks, float radius);

	void SetAttribs(GLuint program);
	void DisableAttribs(GLuint program);
	void Draw(Renderer& renderer);

	inline std::vector<Geometry::VERTEX>& GetVertices() { return vertices; }
	inline const std::vector<Geometry::VERTEX>& GetVertices() const { return vertices; }
	inline GLuint GetIndexBuffer() const { return IndexBuffer; }
	inline size_t GetIndexCount() const { return IndexCount; }

private:
	static glm::vec3 EvaluateTrefoil(float s, float t);
	vector<VERTEX> vertices;
	GLenum DrawMode; //the way how many vertices define a polygon?
	GLuint IndexBuffer;
	size_t IndexCount;
};