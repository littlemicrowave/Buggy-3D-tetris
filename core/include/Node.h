#pragma once
#include "../include/OpenGLRenderer.h"
using namespace std;

class Node
{
public:
	Node();
	Node(const string_view name);

	virtual ~Node() {}
	virtual void Update(float frametime);
	virtual void Render(Renderer& renderer, GLuint program);
	void AddNode(shared_ptr<Node> node);
	inline Node* GetParent() { return parent; }
	inline auto& GetNodes() { return childNodes; }
	inline const auto& GetNodes() const { return childNodes; }
	Node* FindNode(const string_view& name);
	inline const string& GetName() const { return Name; }
	inline void SetName(const string_view& name) { Name = name; }
	inline void SetPos(const glm::vec3& pos)
	{
		model[3][0] = pos.x;
		model[3][1] = pos.y;
		model[3][2] = pos.z;
	}

	inline glm::vec3 GetPos()
	{
		return model[3];
	}

	inline glm::mat4& Matrix()
	{
		return model;
	}

	inline void SetMatrix(const glm::mat4& m) { model = m; }
	inline glm::mat4 GetWorldMatrix() const { return parent ? parent->GetWorldMatrix() * model : model; }
	inline glm::vec3& Velocity() { return velocity; }
	inline void SetVelocity(const glm::vec3& v) { velocity = v; }
	inline glm::vec3& Acceleration() { return acceleration; }
	inline void SetAcceleration(const glm::vec3& a) { acceleration = a; }
	inline float GetRadius() const { return radius; }
	inline void SetRadius(float r) { radius = r; }
	inline void RotateAxisAngle(const glm::vec3& axis, float angle)
	{
		rotationAxis = glm::normalize(axis);
		rotationAngle = angle;
		//glm::vec3 pos = GetPos();
		model = glm::rotate(model, rotationAngle, rotationAxis);
		//SetPos(pos);
	}

	inline glm::vec3& GetRotationAxis() { return rotationAxis; }
	inline void SetRotationAxis(const glm::vec3& axis) { RotateAxisAngle(axis, rotationAngle); }
	inline void SetRotationAngle(float angle) { RotateAxisAngle(rotationAxis, angle); ; }
	inline float GetRotationAngle() { return rotationAngle; }
	inline float GetRotationSpeed() { return rotationSpeed; }
	inline void SetRotationSpeed(float speed) { rotationSpeed = speed; }

protected:
	glm::mat4 model; //transformation matrix
	Node* parent;
	vector<shared_ptr<Node>> childNodes;
	glm::vec3 velocity;
	glm::vec3 acceleration;
	float radius; //how much space node occupies (currently not used)
	glm::vec3 rotationAxis;
	float rotationAngle;
	float rotationSpeed;
private:
	string Name;

};