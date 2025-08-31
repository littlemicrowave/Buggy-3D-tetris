#include "../include/Node.h"

Node::Node() : 
	model(1.0f), 
	parent(nullptr), 
	velocity(0.0f), 
	acceleration(0.0f), 
	radius(1.0f), 
	rotationAxis(.0f, 1.f, .0f), 
	rotationAngle(0.f), 
	rotationSpeed(0.f)
{
}

Node::Node(const string_view name): 
	model(1.0f), 
	parent(nullptr), 
	Name(name), 
	velocity(0.0f), 
	acceleration(0.0f), 
	radius(1.0f),
	rotationAxis(.0f, 1.f, .0f),
	rotationAngle(0.f),
	rotationSpeed(0.f)
{
}

void Node::Update(float frametime)
{
	// update child nodes
	auto pos = GetPos();
	pos += velocity * frametime;
	velocity += acceleration * frametime;
	if (rotationSpeed != 0.0f)
	{
		model = glm::rotate(glm::mat4(1.0f), rotationAngle, rotationAxis);
		rotationAngle += rotationSpeed * frametime;
		static constexpr float twoPi = glm::two_pi<float>();
		while (rotationAngle > twoPi) rotationAngle -= twoPi;
		while (rotationAngle < -twoPi) rotationAngle += twoPi;
	}
	SetPos(pos);
	for (int i = 0; i < childNodes.size(); i++)
		childNodes[i]->Update(frametime);
}

void Node::Render(Renderer& renderer, GLuint program)
{
	for (int i = 0; i < childNodes.size(); i++)
		childNodes[i]->Render(renderer, program);
}

void Node::AddNode(shared_ptr<Node> node)
{
	node->parent = this;
	childNodes.push_back(node);
}

Node* Node::FindNode(const string_view& name)
{
	if (Name == name)
		return this;
	for (int i = 0; i < childNodes.size(); i++)
	{
		Node *n = childNodes[i]->FindNode(name);
		if (n)
			return n;
	}
	return nullptr;
}
