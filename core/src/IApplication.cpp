#include "../include/IApplication.h"
#include "../include/OpenGLRenderer.h"

//initializing a static pointer to be used in WndProc (more correct way is also define its initial value here
IApplication* IApplication::AppSingleton;

IApplication::IApplication(): 
	screenWidth(0), 
	screenHeight(0), 
	window(nullptr),
	ApplicationActive(false),
	MousePosDelta(0.0f)
{
	//defining static pointer here
	AppSingleton = this;
	memset(MouseButtonStates, 0, 8);
}

IApplication::~IApplication()
{
	AppSingleton = nullptr;
}

bool IApplication::Create(int32_t resX, int32_t resY, const std::string& title)
{
	window = MakeWindow(resX, resY, title);
	if (window)
	{
		screenWidth = resX;
		screenHeight = resY;
		//init high performance mouse
		InitMouse(window);
		//creating renderer
		renderer = std::make_unique<OpenGLRenderer>();
		if (!renderer->Create())
			return false;
		// call pure virtual game function our IApplication is abstract class i.e. interface with virtual functions which can be overloaded
		if (OnCreate())
		{
			SetActive(true);
			return true;
		}
		return false;
	}
	return false;
}

void IApplication::Run()
{
	MSG msg;
	bool gotMsg = false;
	PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE);
	while (msg.message != WM_QUIT)
	{
		if (IsActive())
			gotMsg = PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE); //when application is active i.e. not minimized PeekMessage don't wait for message to arrive
		else
			gotMsg = GetMessage(&msg, nullptr, 0, 0); //this one waits for message and blocks main loop
		if (gotMsg)
		{
			TranslateMessage(&msg);
			DispatchMessage(&msg);
		}
		if (msg.message != WM_QUIT)
		{
			timer.EndTimer();
			timer.BeginTimer();
			Sleep(10);
			//read mouse status? input?
			MousePosDelta = ReadMouse(MouseButtonStates);
			//game loop begins
			OnUpdate(timer.GetElapsedSeconds());
			OnDraw(*GetRenderer());
			renderer->Flip();
		}
	}

	ReleaseMouse();
	OnDestroy();
	renderer = nullptr;
}

void IApplication::Close()
{
	PostQuitMessage(0);
}

void IApplication::SetActive(bool set)
{
	ApplicationActive = set;
	timer.BeginTimer();
}

void IApplication::Debug(const wchar_t* msg)
{
	OutputDebugStringW(msg);
}

void IApplication::Debug(const char* msg)
{
	OutputDebugStringA(msg);
}

void IApplication::Debug(const std::string& msg)
{
	OutputDebugStringA(msg.c_str());
}

bool IApplication::OnCreate()
{
	return true;
}

void IApplication::OnDestroy()
{
}

void IApplication::OnUpdate(float frametime)
{
	Debug(std::string("Framerate: ") + std::to_string(1.0f / frametime) + "\n");
}

void IApplication::OnDraw(Renderer& renderer)
{
	renderer.Clear(1.0f, 0.0f, 0.0f, 1.0f);
}

bool IApplication::IsKeyDown(uint32_t keyCode) //faster then message handling
{
	return GetAsyncKeyState(keyCode);
}

bool IApplication::IsMouseButtonDown(uint32_t buttonIndex)
{
	return buttonIndex < 8 ? MouseButtonStates[buttonIndex] : false;
}

bool IApplication::OnEvent(UINT message, WPARAM wParam, LPARAM lParam) //event hanlder
{
	switch (message)
	{
		//there is a bug with a framtime when window is dragged. neccessary to add a messge handler
	case WM_SIZE:
		if (wParam == SIZE_MINIMIZED)
		{
			SetActive(false);
		}
		else if (wParam == SIZE_MAXIMIZED || wParam == SIZE_RESTORED)
		{
			RECT rect;
			::GetClientRect(GetWindow(), &rect);
			const int32_t windowWidth = rect.right - rect.left;
			const int32_t windowHeight = rect.bottom - rect.top;
			if (windowWidth != screenWidth || windowHeight != screenHeight)
			{
				screenWidth = windowWidth;
				screenHeight = windowHeight;
				if (renderer)
				{
					renderer->SetViewport({ 0,0,screenWidth, screenHeight });
					OnScreenChanged(screenWidth, screenHeight);
				}
			}
			SetActive(true);
		}
		return true;
		break;
	case WM_KEYDOWN:
		return OnKeyDown((uint32_t)wParam);;
		break;
	case WM_LBUTTONDOWN: //mouse handlers
		OnMouseBegin(0, glm::vec2(LOWORD(lParam), HIWORD(lParam)));
		break;
	case WM_MBUTTONDOWN:
		OnMouseBegin(1, glm::vec2(LOWORD(lParam), HIWORD(lParam)));
		break;
	case WM_RBUTTONDOWN:
		OnMouseBegin(2, glm::vec2(LOWORD(lParam), HIWORD(lParam)));
		break;
	case WM_LBUTTONUP:
		OnMouseEnd(0, glm::vec2(LOWORD(lParam), HIWORD(lParam)));
		break;
	case WM_MBUTTONUP:
		OnMouseEnd(1, glm::vec2(LOWORD(lParam), HIWORD(lParam)));
		break;
	case WM_RBUTTONUP:
		OnMouseEnd(2, glm::vec2(LOWORD(lParam), HIWORD(lParam)));
		break;
	case WM_MOUSEMOVE:
		{
		int32_t pointerIndex = -1;
		if ((wParam & MK_LBUTTON) != 0) pointerIndex = 0;
		else if ((wParam & MK_MBUTTON) != 0) pointerIndex = 1;
		else if ((wParam & MK_RBUTTON) != 0) pointerIndex = 2;
		if (pointerIndex != -1)
			return OnMouseDrag(pointerIndex, glm::vec2(LOWORD(lParam), HIWORD(lParam)));
		}
		break;
	default:
		break;
	}
	return false;
}

HWND IApplication::MakeWindow(int32_t width, int32_t height, const std::string& title)
{
	/* GLUT is much easier to create a window ready for graphics

		void display() {
		glClear(GL_COLOR_BUFFER_BIT); // Clear the window
		// Render something here (optional)
		glFlush(); // Ensure rendering is finished
	}

	int main(int argc, char **argv) {
		glutInit(&argc, argv);                // Initialize GLUT
		glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB); // Set display mode
		glutInitWindowSize(500, 500);         // Set window size
		glutInitWindowPosition(100, 100);     // Set window position
		glutCreateWindow("GLUT Example");     // Create window with title

		glClearColor(0.0, 0.0, 0.0, 1.0);     // Set clear color to black
		glutDisplayFunc(display);             // Set the display callback

		glutMainLoop();                       // Start the main loop
		return 0;
	}
	*/
	
	
	//get handle to itself
	HINSTANCE inst = GetModuleHandle(0);
	//define window style
	DWORD windowStyle = 0;
	windowStyle = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_THICKFRAME | WS_MINIMIZEBOX | WS_MAXIMIZEBOX;
	//define window class and basic stuff
	WNDCLASS wc;
	memset(&wc, 0, sizeof(WNDCLASS));
	wc.style = CS_HREDRAW | CS_VREDRAW; //how window is redrawn styles
	wc.lpfnWndProc = (WNDPROC)WndProc; //pointer to function which handle messages
	wc.hInstance = inst; //handle to our process
	wc.hIcon = LoadIcon(0, IDI_APPLICATION); //icon
	wc.hCursor = LoadCursor(0, IDC_ARROW); //cursor
	wc.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH); //backgorund color
	wc.lpszClassName = L"GRAPHICSENGINE_WNDCLASS"; //class name
	if (!RegisterClass(&wc))
	{
		Debug("Failed to register window class!");
		return nullptr;
	}
	
	//create the window
	std::wstring widestr = std::wstring(title.begin(), title.end());
	HWND window = CreateWindowW(wc.lpszClassName, widestr.c_str(), windowStyle, CW_USEDEFAULT, CW_USEDEFAULT, width, height, nullptr, nullptr, inst, nullptr);
	if (!window)
	{
		Debug("Failed to create window!");
		return nullptr;
	}
	SetWindowLongW(window, GWL_STYLE, windowStyle);
	RECT clientArea = { 0, 0, width, height };
	AdjustWindowRectEx(&clientArea, windowStyle, false, 0);
	SetWindowPos(window, nullptr, 0, 0, clientArea.right - clientArea.left, clientArea.bottom - clientArea.top, SWP_NOZORDER | SWP_NOMOVE | SWP_SHOWWINDOW);
	UpdateWindow(window);
	ShowWindow(window, SW_SHOWNORMAL);
	return window;
}

long __stdcall IApplication::WndProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam)
{
	
	switch (message)
	{
	case WM_DESTROY:
		PostQuitMessage(0);
		return 0;
		break;
	case WM_CREATE:
		SetForegroundWindow(hwnd);
		break;
	case WM_CLOSE:
		DestroyWindow(hwnd);
		return 0;
		break;
	default:
		break;
	}

	bool callDefWndProc = true;
	IApplication* app = IApplication::GetApp();
	if (app)
	{
		callDefWndProc = !app->OnEvent(message, wParam, lParam);
	}
	if (callDefWndProc)
	{
		return (long)DefWindowProc(hwnd, message, wParam, lParam);
	}
	return 0;
}

//hight performance mouse with DirectInput
#define DIRECTNPUT_VERSION 0x0800 //available from windows vista
#include <dinput.h>
//adding custom libraries
#pragma comment(lib, "dxguid.lib")
#pragma comment(lib, "dinput8.lib")

LPDIRECTINPUT8 DI = nullptr;
LPDIRECTINPUTDEVICE8 Mouse = nullptr;

void IApplication::InitMouse(HWND hwnd) //looks like IOCTL driver stuff
{
	DirectInput8Create(GetModuleHandle(NULL), DIRECTINPUT_VERSION, IID_IDirectInput8, (void**)&DI, NULL);
	DI->CreateDevice(GUID_SysMouse, &Mouse, NULL);
	Mouse->SetDataFormat(&c_dfDIMouse2);
	Mouse->SetCooperativeLevel(hwnd, DISCL_NONEXCLUSIVE | DISCL_FOREGROUND);
	Mouse->Acquire();
}

glm::vec2 IApplication::ReadMouse(uint8_t* buttons)
{
	glm::vec2 mouseDelta(0.0f);
	if (Mouse)
	{
		DIMOUSESTATE2 dims2;
		memset(&dims2, 0, sizeof(dims2));
		HRESULT hr = Mouse->GetDeviceState(sizeof(DIMOUSESTATE2), &dims2);
		if (FAILED(hr))
			hr = Mouse->Acquire();
		else
		{
			mouseDelta.x = (float)dims2.lX;
			mouseDelta.y = (float)dims2.lY;
			memcpy(buttons, dims2.rgbButtons, 8);
		}
	}
	return mouseDelta;
}
	

void IApplication::ReleaseMouse()
{
	if (Mouse)
	{
		Mouse->Unacquire();
		Mouse->Release();
		Mouse = nullptr;
	}
	if (DI)
	{
		DI->Release();
		DI = nullptr;
	}
}
