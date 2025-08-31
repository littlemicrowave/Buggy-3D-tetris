#include "TheApp.h"
using namespace std;
TheApp::TheApp() : vertexShader(0), fragmentShader(0), program(0), texture(0)
{
}

bool TheApp::OnCreate()
{
	OpenGLRenderer* renderer = (OpenGLRenderer*)GetRenderer();
	vertexShader = renderer->CreateVertexShaderFromFile("phongshader.vert");
	fragmentShader = renderer->CreateFragmentShaderFromFile("phongshader.frag");
	program = renderer->CreateProgram(vertexShader, fragmentShader);
	//texture = renderer->CreateTexture("texture.jpg");
	if (!vertexShader || !fragmentShader || !program )
		return false;

	/*
	//setting view position (camera)
	renderer->SetViewMatrix(glm::lookAt(glm::vec3(.0f, .0f, 10.f), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f)));
	renderer->SetProjectionMatrix(glm::perspective(.6f, GetAspect(), 1.f, 500.f));
	*/

	//generate geometry
	sphere = std::make_shared<Geometry>(); //shared or unique pointers self destruct pointed object out of scope
	sphere->GenSphere(glm::vec3(0.5f, 0.5f, 0.5f));
	cube = std::make_shared<Geometry>();
	cube->GenCube(glm::vec3(1.f, 1.f, 1.f)); //+
	plane = std::make_shared<Geometry>();
	plane->GenQuad(glm::vec2(8.f, 10.f), glm::vec3(0.f, -0.5f, 0.f));
	//init materaial
	materials.push_back(std::make_shared<Material>());
	materials[0]->Ambient = glm::vec4(.0f, .0f, .0f, 1.0f);
	materials[0]->Diffuse = glm::vec4(1.f, 1.f, 1.f, 1.f);
	materials[0]->Specular = glm::vec4(2.0f, 1.0f, 1.0f, 1.0f);
	materials[0]->BaseColor = glm::vec4(1.0f, 0.f, 0.f, 1.f);
	materials.push_back(std::make_shared<Material>());
	materials[1]->Ambient = glm::vec4(.0f, .0f, .0f, 1.0f);
	materials[1]->Diffuse = glm::vec4(1.f, 1.f, 1.f, 1.f);
	materials[1]->Specular = glm::vec4(2.0f, 1.0f, 1.0f, 1.0f);
	materials[1]->BaseColor = glm::vec4(.0f, 0.f, 0.f, 1.f);
	//material->Emissive = glm::vec4(1.0f, .0f, .0f, 1.0f);

	//create scene root
	SceneRoot = make_unique<Node>();
	//create camera
	std::shared_ptr camera = std::make_shared<CameraNode>();
	camera->SetName("Cam1");
	camera->SetAspect(GetAspect());
	camera->SetPos({ 0, 0, 10 });
	SceneRoot->AddNode(camera);
	//create controller
	std::shared_ptr Ctrl = std::make_shared<ControllerNode>();
	Ctrl->SetControlNode(camera);
	SceneRoot->AddNode(Ctrl);
	SceneRoot->AddNode(make_shared<GeometryNode>(plane, materials[1]));
	//SceneRoot->GetNodes().back()->RotateAxisAngle({ 0, 1, 0 }, glm::pi<float>());
	InitMainShape();
	/*
	for (size_t i = 0; i < 5; i++)
	{
		//creating new node and setting material and texture
		auto node = make_shared<GeometryNode>(sphere, material);
		node->SetTexture(0, texture);
		node->SetPos(glm::vec3(glm::linearRand(-2.f, 2.0f), glm::linearRand(-2.f, 2.0f), glm::linearRand(-5.f, 0.0f)));
		//node->SetVelocity(glm::vec3(glm::linearRand(-5.f, 5.0f), glm::linearRand(-5.f, 5.0f), glm::linearRand(-5.f, 5.0f)));
		node->SetVelocity({ 0.0f, 11.0f, 0.0f });
		node->SetAcceleration({ 0.0f, -9.81f, 0.0f });
		SetRandomRotation(*node);
		if (glm::linearRand(0, 5) == 0)
		{
			
			for (int j = 0; j < 3; j++)
			{
			auto node2 = make_shared<GeometryNode>(sphere, material);
			node2->SetTexture(0, texture);
			node2->SetPos({ 0.0f, 1. * (j + 1), 0.0f });
			node->AddNode(node2);
			}


		}
		SceneRoot->AddNode(node);

	}*/
	return true;
}

void TheApp::OnDestroy()
{
	//sphere = nullptr;
	//SceenRoot = nullptr
	glDeleteTextures(1, &texture);
	glDeleteProgram(program);
	glDeleteShader(vertexShader);
	glDeleteShader(fragmentShader);

}

void TheApp::OnUpdate(float frametime)
{
	Debug(string("Framerate: ") + to_string(frametime) + "\n");
	if (SceneRoot)
	{
		SceneRoot->Update(frametime);
		EnableGravity();
		auto pos = mainShape->GetPos();
		bool LeftArrow = IsKeyDown(VK_LEFT);
		bool RightArrow = IsKeyDown(VK_RIGHT);
		bool SpaceBar = IsKeyDown(VK_SPACE);
		if (!CollisionWithShapes())
		{
			if (!keystates.wasLeftArrowDown && LeftArrow)
				pos += glm::vec3({ -1, 0, 0 });
			if (!keystates.wasRightArrowDown && RightArrow)
				pos += glm::vec3({ 1, 0, 0 });
			if (!keystates.wasSpaceKeyDown && SpaceBar)
				RotateTetrisShape();
			mainShape->SetPos(pos);
			CollisionWithSides();
			keystates.wasRightArrowDown = RightArrow;
			keystates.wasLeftArrowDown = LeftArrow;
			keystates.wasSpaceKeyDown = SpaceBar;
		} 
		else
			{
				glm::vec3 mainPos = mainShape->GetPos();
				mainShape->SetPos(glm::round(mainPos));
				mainShape->SetAcceleration({ 0.f,0.f, 0.f });
				mainShape->SetVelocity({ 0.f,0.f, 0.f });
				InitMainShape();
			}
		//main shape collisioncheck of cubes with ground and sides
		for (auto& node : mainShape->GetNodes())
		{
			glm::mat4 worldPos = node->GetWorldMatrix();
			glm::vec3 mainPos = mainShape->GetPos();
			if (worldPos[3][1] <= -5.f)
			{
				glm::vec3 mainPos = mainShape->GetPos();
				mainShape->SetPos(glm::round(mainPos));
				mainShape->SetAcceleration({ 0.f,0.f, 0.f });
				mainShape->SetVelocity({ 0.f,0.f, 0.f });
				InitMainShape();
				break;
			}
		}
		CheckLines();
		CollisionCheck();
		BottomCheck();

	}
}

void TheApp::OnDraw(Renderer& renderer)
{
	renderer.Clear(.5f, .5f, .5f, 1.0f);
	glUseProgram(program);
	//renderer.SetTexture(program, texture, 0, "texture01");
	//sphere->SetAttribs(program);
	//set uniforms
	//static float x = 0.0f;
	//model = glm::rotate(glm::mat4(1.0f), x, glm::vec3(0.0f, 1.0f, 0.0f));
	//x += 0.01f;
	//OpenGLRenderer::SetUniformMatrix4(program, "modelMatrix", model);
	//glm::mat4 mvp = renderer.GetProjectionMatrix() * renderer.GetViewMatrix() * model;
	//OpenGLRenderer::SetUniformMatrix4(program, "modelViewProjectionMatrix", mvp);
	//Activate camera
	CameraNode* camera = (CameraNode*)SceneRoot->FindNode("Cam1");
	camera->Activate(renderer);
	//set camera
	OpenGLRenderer::SetUniformVec3(program, "cameraPosition", -renderer.GetViewMatrix()[3]);
	//set light direction
	glm::vec3 lightDirection(glm::normalize(glm::vec3(1.0f, 0.1f, -1.0f)));
	OpenGLRenderer::SetUniformVec3(program, "lightDirection", lightDirection);
	//material->SetToProgram(program);
	//sphere->Draw(renderer);
	if (SceneRoot)
	{
		SceneRoot->Render(renderer, program);
	}
}

void TheApp::OnScreenChanged(uint32_t widthPixels, uint32_t heightPixels)
{
	//GetRenderer()->SetProjectionMatrix(glm::perspective(.61f, GetAspect(), 1.f, 500.f)); without cameraNode
	if (SceneRoot)
	{
		CameraNode* camera = (CameraNode*)SceneRoot->FindNode("Cam1");
		camera->SetAspect(GetAspect());
	}
}

bool TheApp::OnKeyDown(uint32_t keyCode)
{
	if (keyCode == VK_ESCAPE)
	{
		Close();
		return true;
	}
	return false;
}


void TheApp::SetRandomRotation(Node& node) const
{
	glm::vec3 axis({ glm::linearRand(-1.0f, 1.0f), glm::linearRand(-1.0f, 1.0f), glm::linearRand(-1.0f, 1.0f) });
	node.SetRotationAxis(axis);
	node.SetRotationAngle(glm::linearRand(.0f, glm::two_pi<float>()));
	node.SetRotationSpeed(glm::linearRand(-2.f, 2.f));
}
//Tetris stuff

bool TheApp::CollisionWithShapes()
{
	auto allShapes = SceneRoot->GetNodes();
	auto mainShapeCubes = mainShape->GetNodes();
	int amountOfShapes = allShapes.size() - 4; //camera, camera ctrl, background plane and mainshape excluding
	if(amountOfShapes != 0)
	for (int i = 3; i < amountOfShapes + 3; i++)
	{
		auto ShapeCubes = allShapes[i]->GetNodes();
		for (int j = 0; j < 4; j++)
		{
			auto mainCubePos = glm::round(mainShapeCubes[j]->GetWorldMatrix()[3]);
			
			for (int k = 0; k < ShapeCubes.size(); k++)
			{
				auto ShapeCubePos = ShapeCubes[k]->GetWorldMatrix()[3];
				if (mainCubePos.y-1 <= ShapeCubePos.y && ShapeCubePos.x == mainCubePos.x)
					return true;
			}
		}
	}
	return false;
}

bool TheApp::CollisionWithSides()
{
	for (auto& node : mainShape->GetNodes())
	{
		glm::mat4 worldPos = node->GetWorldMatrix();
		glm::vec3 mainPos = glm::round(mainShape->GetPos());
		if (worldPos[3][0] < -3.1)
		{
			mainShape->SetPos(mainPos + glm::vec3(1.f, 0, 0));
			return true;
		}
		if (worldPos[3][0] > 3)
		{
			mainShape->SetPos(mainPos + glm::vec3(-1.f, 0, 0));
			return true;
		}
		if (worldPos[3][1] < -5)
		{
			return true;
		}
	}
	return false;
}

void TheApp::RotateTetrisShape() 
{
	glm::vec3 axis({0,0,1});
	auto orig = mainShape->Matrix();
	mainShape->RotateAxisAngle(axis, glm::half_pi<float>());
	if (CollisionWithShapes() || CollisionWithSides())
		mainShape->SetMatrix(orig);
	//node.SetRotationSpeed(0);
}

std::shared_ptr<Node> TheApp::GenTetrisShape(uint8_t shapeID)
{
	shared_ptr<Node> shapeRoot = make_shared<Node>();
	shapeRoot->SetPos(glm::vec3(0, 0, 0));
	for (int i = 0; i < 4; i++)
		shapeRoot->AddNode(make_shared<GeometryNode>(cube, materials[0]));
	auto cubes = shapeRoot->GetNodes();
	if (shapeID == 0)
	{
		cubes[1]->SetPos(glm::vec3(1, 0, 0));
		cubes[2]->SetPos(glm::vec3(0, 1, 0));
		cubes[3]->SetPos(glm::vec3(1, 1, 0));
	}
	else if (shapeID == 1)
	{
		cubes[1]->SetPos(glm::vec3(1, 0, 0));
		cubes[2]->SetPos(glm::vec3(2, 0, 0));
		cubes[3]->SetPos(glm::vec3(3, 0, 0));
	}
	else if (shapeID == 2)
	{
		cubes[1]->SetPos(glm::vec3(1, 0, 0));
		cubes[2]->SetPos(glm::vec3(1, 1, 0));
		cubes[3]->SetPos(glm::vec3(2, 1, 0));
	}
	else if (shapeID == 3)
	{
		cubes[1]->SetPos(glm::vec3(-1, 0, 0));
		cubes[2]->SetPos(glm::vec3(-1, 1, 0));
		cubes[3]->SetPos(glm::vec3(-2, 1, 0));
	}
	else if (shapeID == 4)
	{
		cubes[1]->SetPos(glm::vec3(-1, 0, 0));
		cubes[2]->SetPos(glm::vec3(-1, 1, 0));
		cubes[3]->SetPos(glm::vec3(-1, 2, 0));
	}
	else if (shapeID == 5)
	{
		cubes[1]->SetPos(glm::vec3(1, 0, 0));
		cubes[2]->SetPos(glm::vec3(1, 1, 0));
		cubes[3]->SetPos(glm::vec3(1, 2, 0));
	}
	else if (shapeID == 6)
	{
		cubes[1]->SetPos(glm::vec3(0, 1, 0));
		cubes[2]->SetPos(glm::vec3(1, 1, 0));
		cubes[3]->SetPos(glm::vec3(-1, 1, 0));
	}
	return shapeRoot;
}

void TheApp::InitMainShape(void)
{
	SceneRoot->AddNode(GenTetrisShape(glm::linearRand<int>(0, 6)));
	mainShape = (SceneRoot->GetNodes()).back();
	mainShape->SetAcceleration({ 0.0f, -9.81f/2, 0.0f });
	mainShape->SetPos({ 0,10, 0 });
}

void TheApp::CheckLines(void)
{
	auto allShapes = SceneRoot->GetNodes();
	constexpr float Y_TOLERANCE = 0.1f;
	std::vector<int> shapeIndexes;
	std::vector<int> cubeIndexes;
	int amountOfShapes = allShapes.size() - 4; // Exclude camera, control, and main shape
	if (amountOfShapes <= 0) return;
		for (float Y = -6; Y < 10; ++Y) {
		// Find all matching cubes at this Y position
		for (int i = 3; i < amountOfShapes + 3; ++i) {
			auto ShapeCubes = allShapes[i]->GetNodes();
			for (int j = 0; j < ShapeCubes.size(); ++j) {
				auto cubePos = ShapeCubes[j]->GetWorldMatrix()[3];
				if (std::abs(cubePos.y - Y) < Y_TOLERANCE) {
					shapeIndexes.push_back(i);
					cubeIndexes.push_back(j);
				}
			}
		}
		if (cubeIndexes.size() >= 7) {
			// Sort both shapeIndexes and cubeIndexes in descending order together
			for (int n = 0; n < cubeIndexes.size(); ++n) {
				for (int m = n + 1; m < cubeIndexes.size(); ++m) {
					if (shapeIndexes[n] < shapeIndexes[m] ||
						(shapeIndexes[n] == shapeIndexes[m] && cubeIndexes[n] < cubeIndexes[m])) {
						std::swap(shapeIndexes[n], shapeIndexes[m]);
						std::swap(cubeIndexes[n], cubeIndexes[m]);
					}
				}
			}

			for (int k = 0; k < shapeIndexes.size(); ++k) {
				CubeDeleter(shapeIndexes[k], cubeIndexes[k]);
			}
		}

		shapeIndexes.clear();
		cubeIndexes.clear();
	}
}

void TheApp::CubeDeleter(int shapeIndex, int cubeIndex)
{
	auto& nodes = SceneRoot->GetNodes();
	if (shapeIndex < nodes.size())
	{
		auto& cubes = nodes[shapeIndex]->GetNodes();
		if (cubeIndex < cubes.size()) {
			cubes.erase(cubes.begin() + cubeIndex);
		}
		else {
			IApplication::Debug("Invalid cube index in CubeDeleter");
		}
	}
	IApplication::Debug("Invalid shape index in CubeDeleter");
}

void TheApp::EnableGravity()
{
	auto& nodes = SceneRoot->GetNodes();
	int amountOfShapes = nodes.size() - 4;
	for (int i = 3; i < amountOfShapes + 3; i++)
	{
		nodes[i]->SetVelocity({ 0.0f, -4, 0.0f });
	}
}

void TheApp::CollisionCheck() {
	auto& allShapes = SceneRoot->GetNodes();
	int amountOfShapes = allShapes.size() - 3; // Exclude camera, control, and background plane
	if (amountOfShapes <= 0) return;

	constexpr float X_TOLERANCE = 0.001f; // Tolerance for X-axis comparison
	constexpr float Y_OFFSET = 1.0f;     // Y-axis offset for collision check

	// Iterate over all shapes except the last
	for (int i = 3; i < amountOfShapes + 2; i++) {
		auto ShapeCubes = allShapes[i]->GetNodes();
		// Compare with subsequent shapes to avoid redundant checks
		for (int a = i + 1; a < amountOfShapes + 3; a++) {
			auto ShapeCubes2 = allShapes[a]->GetNodes();
			// Check collisions between cubes of shape i and shape a
			for (int j = 0; j < ShapeCubes.size(); j++) {
				auto CubePos = ShapeCubes[j]->GetWorldMatrix()[3]; //

				for (int k = 0; k < ShapeCubes2.size(); k++) {
					auto Cube2Pos = ShapeCubes2[k]->GetWorldMatrix()[3];
					// Check for collision
					if (std::abs(CubePos.x - Cube2Pos.x) < X_TOLERANCE &&
						CubePos.y - Y_OFFSET <= Cube2Pos.y) {
						// Stop the parent shape's movement if a collision is detected
						auto parent = ShapeCubes[j]->GetParent();
						if (parent->Velocity() != glm::vec3( 0, 0, 0)) {
							parent->SetPos(glm::round(parent->GetPos())); // Align to the grid
							parent->SetVelocity({ 0, 0, 0 });
							parent->SetAcceleration({ 0, 0, 0 });
						}
					}
				}
				break;
			}
		}
	}

}

void TheApp::BottomCheck() {
	auto& allShapes = SceneRoot->GetNodes();
	constexpr float Y_BOUNDARY = -4.0f; // Define boundary constant
	int amountOfShapes = allShapes.size() - 3; // Exclude camera, camera control, background plane, and main shape
		if (amountOfShapes <= 0) return;
			for (int i = 3; i < amountOfShapes + 3; i++) {
		auto ShapeCubes = allShapes[i]->GetNodes();
		bool shapeStopped = false;
				for (int j = 0; j < ShapeCubes.size(); j++) {
			auto CubePos = glm::round(ShapeCubes[j]->GetWorldMatrix()[3]);
			// Check if the cube is below the boundary
			if (CubePos.y < Y_BOUNDARY) {
				auto parent = ShapeCubes[j]->GetParent();
				if (parent && !shapeStopped) {
					parent->SetPos(glm::round(parent->GetPos()));
					// Stop the parent shape's movement
					parent->SetVelocity({ 0, 0, 0 });
					parent->SetAcceleration({ 0, 0, 0 });
				}
			}
		}
	}
}





