#pragma once
#include "../core/include/IApplication.h"
#include "../core/include/GeometryNode.h"
#include "../core/include/Geometry.h"
#include "../core/include/Material.h"
#include "../core/include/CameraNode.h"
#include "../core/include/WASDController.h"

typedef struct _keyStates
{
	bool wasSpaceKeyDown = false;
	bool wasRightArrowDown = false;
	bool wasLeftArrowDown = false;
}keyStates;

class TheApp :
    public IApplication
{
public:
	TheApp();
	virtual bool OnCreate();
	virtual void OnDestroy();
	virtual void OnUpdate(float frametime);
	virtual void OnDraw(Renderer& renderer);
protected: 
	void OnScreenChanged(uint32_t widthPixels, uint32_t heightPixels) override;
	bool OnKeyDown(uint32_t keyCode) override;
	std::shared_ptr<Node> GenTetrisShape(uint8_t shapeID); //+
	void RotateTetrisShape();
	void InitMainShape(void);
	bool CollisionWithSides();
	bool CollisionWithShapes();
	void CheckLines(void);
	void CubeDeleter(int shapeIndex, int cubeIndex);
	void EnableGravity();
	void CollisionCheck();
	void BottomCheck();
private:
	GLuint vertexShader;
	GLuint fragmentShader;
	GLuint program;
	GLuint texture;
	//glm::mat4 model; //transformation matrix
	std::shared_ptr<Geometry> cube; //+
	std::shared_ptr<Geometry> sphere; 
	vector<std::shared_ptr<Material>> materials;
	std::shared_ptr<Node> mainShape; //+
	std::shared_ptr<Geometry> plane;
	keyStates keystates;
	unique_ptr<Node> SceneRoot;
	//testing rotaion
	void SetRandomRotation(Node& node) const;
};

