#pragma once
#define WIN32_LEAN_AND_MEAN
#include <Windows.h>
#include <string>
#include <vector>
#include <array>
#include <memory>
#include <fstream>
#include <iterator>
#include <string_view>

#include "Timer.h"
#include "IRenderer.h"

class IApplication //interface class
{
public:
	IApplication();
	~IApplication();
	bool Create(int32_t resX, int32_t resY, const std::string& title);
	void Run();

	inline int32_t GetWidth() const { return screenWidth; }
	inline int32_t GetHeight() const { return screenHeight;  }
	inline HWND GetWindow() const { return window; }
	inline bool IsActive() const { return ApplicationActive; }
	inline float GetFrameTime() const { return timer.GetElapsedSeconds(); }
	static IApplication* GetApp() { return AppSingleton; }
	inline Renderer* GetRenderer() { return renderer.get(); } //getting pointer to actual renderer object from  unique_ptr
	inline float GetAspect() const { return (float)screenWidth / (float)screenHeight; }
	void Close();

	void SetActive(bool set);

	static void Debug(const wchar_t* msg);
	static void Debug(const char* msg);
	static void Debug(const std::string& msg);

	virtual bool OnCreate();
	virtual void OnDestroy();
	virtual void OnUpdate(float frametime);
	virtual void OnDraw(Renderer& renderer);
	static bool IsKeyDown(uint32_t keyCode); //asynckey state

	//high performance mouse stuff
	const glm::vec2& GetMousePosDelta() const { return MousePosDelta; }
	bool IsMouseButtonDown(uint32_t buttonIndex);


protected:
	virtual bool OnEvent(UINT message, WPARAM wParam, LPARAM lParam);
	virtual void OnScreenChanged(uint32_t widthPixels, uint32_t heightPixels) {}
	virtual bool OnKeyDown(uint32_t keyCode) { return false; } //handling messages
	virtual bool OnMouseBegin(int32_t buttonIndex, const glm::vec2& point) { return false; }
	virtual bool OnMouseDrag(int32_t buttonIndex, const glm::vec2& point) { return false; }
	virtual bool OnMouseEnd(int32_t buttonIndex, const glm::vec2& point) { return false; }

private:
	static HWND MakeWindow(int32_t width, int32_t height, const std::string& title);
	static long WINAPI WndProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam);
	//high performance mouse stuff
	static void InitMouse(HWND hwnd);
	static glm::vec2 ReadMouse(uint8_t* buttons);
	static void ReleaseMouse();

private:
	//app data
	Timer timer;
	int32_t screenWidth;
	int32_t screenHeight;
	static IApplication* AppSingleton;
	bool ApplicationActive;
	HWND window;
	glm::vec2 MousePosDelta;
	uint8_t MouseButtonStates[8];
	std::unique_ptr<Renderer> renderer;
};