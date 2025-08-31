#pragma once

#include "../include/Node.h"

class ControllerNode : public Node
{
public:
	ControllerNode() : ControlNode(nullptr), CameraAngle(0.0f) {}
	void Update(float frametime) override;
	void SetControlNode(std::shared_ptr<Node> node) { ControlNode = node;}
private:
	std::shared_ptr<Node> ControlNode;
	glm::vec2 CameraAngle;
};