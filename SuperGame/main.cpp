#include "TheApp.h"

int APIENTRY WinMain(HINSTANCE inst, HINSTANCE prevInst, LPSTR cmdLine, int cmdShow)
{
	std::unique_ptr<TheApp> app = std::make_unique<TheApp>(); //initialitzation of actual game class, which overrides virtual functions of IApplication
	if (!app->Create(1280, 720, "SuperGame"))
	{
		IApplication::Debug("App start failed!");
		return 0;
	}
	app->Run();
	return 0; 
}