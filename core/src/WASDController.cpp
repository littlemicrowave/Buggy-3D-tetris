#include "../include/WASDController.h"

void ControllerNode::Update(float frametime)
{
	if (ControlNode)
	{
		const IApplication* app = IApplication::GetApp();
		constexpr float moveSpeed = 20.0f;
		constexpr float turnSpeed = 0.25f; // rads per sec
		glm::mat4 model(1.0f);
		CameraAngle.x -= app->GetMousePosDelta().y * turnSpeed * frametime;
		CameraAngle.y -= app->GetMousePosDelta().x * turnSpeed * frametime;
		//limit up/down angle
		constexpr float tiltlimit = glm::half_pi<float>() - 0.25f;
		if (CameraAngle.x > tiltlimit) CameraAngle.x = tiltlimit;
		else if (CameraAngle.x < -tiltlimit) CameraAngle.x = -tiltlimit;
		//normalize y -axis rotation
		constexpr float twoPi = glm::two_pi<float>();
		while (CameraAngle.y > twoPi) CameraAngle.y -= twoPi;
		while (CameraAngle.y < -twoPi) CameraAngle.y += twoPi;
		//build new Model matrix;
		model = glm::rotate(model, CameraAngle.y, glm::vec3(0.0f, 1.0f, 0.0f)) * glm::rotate(model, CameraAngle.x, glm::vec3(1.0f, 0.0f, 0.0f));
		//movements
		glm::vec2 move(0.0f);
		auto pos = ControlNode->GetPos();
		float posY = pos.y;

		if (IApplication::IsKeyDown('A')) //IApplication::IsKeyDown(VK_LEFT) ||
			move.x = -moveSpeed;
		else if (IApplication::IsKeyDown('D')) //IApplication::IsKeyDown(VK_RIGHT) ||
			move.x = moveSpeed;
		else if (IApplication::IsKeyDown('W')) // IApplication::IsKeyDown(VK_UP) || 
			move.y = -moveSpeed;
		else if (IApplication::IsKeyDown('S')) // IApplication::IsKeyDown(VK_DOWN) ||
			move.y = moveSpeed;
		if (move.x != 0.0f || move.y != 0.0f)
		{
			//strafe
			glm::vec3 dir(model[0]);
			pos += dir * move.x * frametime;
			dir = model[2];
			pos += dir * move.y * frametime; //actually moves along Z axis 
			pos.y = posY;
		}
		model[3] = glm::vec4(pos, 1.0f);
		ControlNode->SetMatrix(model);
	}
	Node::Update(frametime);
}
