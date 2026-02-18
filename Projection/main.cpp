#include "Headers.h"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Wunused-parameter"

class Scene : public GraphicsScene
{
    static const int nObjects = 2;
    Object *Objects[nObjects];

	BOOL CreateDeviceIndependentResources() { return TRUE; }
	BOOL CreateDeviceDependentResources();
	void DiscardDeviceIndependentResources() { }
	void DiscardDeviceDependentResources();

    public:
    Scene()
    {

    }

    ~Scene()
    {
        for(int i=0; i<nObjects; i++)
        {
            if(Objects[i] != NULL)
            {
                delete Objects[i];
            }
        }
    }

    public:
    void Update();
	void RenderScene(HWND hWnd, HDC hdc);
    void CalculateLayout();
};

BOOL Scene::CreateDeviceDependentResources()
{
    return TRUE;
}

void Scene::DiscardDeviceDependentResources()
{

}

Vector2 point(0.f, 250.f);
Vector2 lineStart(-400.f, 0.f);
Vector2 lineEnd(400.f, 0.f);

void Scene::Update()
{
	static float duration = 6.f;
	static float elapsedTime = 0.f;
    static float InDeltaSeconds = 1.f / 90.f;
	static float currentDegree = 0.f;
	static float rotateSpeed = 180.f;
	static float distance = 250.f;

	static std::random_device rd;
	static std::mt19937 mt(rd());
	static std::uniform_real_distribution<float> randomY(-200.f, 200.f);

	elapsedTime = Math::CLAMP(0.f, duration, elapsedTime + InDeltaSeconds);

	if (elapsedTime == duration) {
		lineStart = Vector2(-400.f, randomY(mt));
		lineEnd = Vector2(400.f, randomY(mt));
		elapsedTime = 0.f;
	}

	// 점 위치 결정
	currentDegree = Math::FMOD(currentDegree + rotateSpeed * InDeltaSeconds, 360.f);
	float sin = 0.f, cos = 0.f;
	Math::GetSinCos(sin, cos, currentDegree);
	point = Vector2(cos, sin) * distance;
}

void Scene::RenderScene(HWND hWnd, HDC hdc)
{
	static float radius = 5.f;
	static std::vector<Vector2> Circle;

    RECT crt;
    GetClientRect(hWnd, &crt);
    float widthOffset = (crt.right - crt.left) / 2.f;
    float heightOffset = (crt.bottom - crt.top) / 2.f;

	if(Circle.empty())
	{
		for(float x = -radius; x <= radius; ++x)
		{
			for(float y = -radius; y <= radius; ++y)
			{
				Vector2 target(x, y);
				float sizeSquared = x * x + y * y; 
				float rr = radius * radius;
				if (sizeSquared < rr)
				{
					Circle.push_back(target);
				}
			}
		}
	}

	for(auto const& v : Circle)
	{
        Vector2 ptCircle = v + point;
		SetPixel(hdc, ptCircle.x + widthOffset, ptCircle.y + heightOffset, Color::Red.ToColorRef());
	}

    Vector2 ptStart = Vector2(lineStart.x + widthOffset, lineStart.y + heightOffset);
    Vector2 ptEnd = Vector2(lineEnd.x + widthOffset, lineEnd.y + heightOffset);
    Vector2 ptPoint = Vector2(point.x + widthOffset, point.y + heightOffset);

    HPEN hPen = CreatePen(PS_SOLID, 1, Color::Black.ToColorRef());
    HPEN hOldPen = (HPEN)SelectObject(hdc, hPen);
    WindowsUtility::DrawLine(hdc, ptStart, ptEnd);
    DeleteObject(SelectObject(hdc, hOldPen));

    hPen = CreatePen(PS_SOLID, 1, Color::Red.ToColorRef());
    hOldPen = (HPEN)SelectObject(hdc, hPen);
    WindowsUtility::DrawLine(hdc, ptStart, ptPoint);
    DeleteObject(SelectObject(hdc, hOldPen));

	Vector2 unitV = (ptEnd - ptStart).GetNormalize();
	Vector2 u = ptPoint - ptStart;
	Vector2 projV = unitV * (u.Dot(unitV));
	Vector2 projectedPoint = ptStart + projV;
	float distance = (projectedPoint - ptPoint).Length();

	for(auto const& v : Circle) {
        Vector2 ptCircle = v + projectedPoint;
        SetPixel(hdc, ptCircle.x, ptCircle.y, Color::Magenta.ToColorRef());
	}

	// 투영 라인 그리기
    hPen = CreatePen(PS_SOLID, 1, Color::Gray.ToColorRef());
    hOldPen = (HPEN)SelectObject(hdc, hPen);
    WindowsUtility::DrawLine(hdc, projectedPoint, ptPoint);
    DeleteObject(SelectObject(hdc, hOldPen));
}

void Scene::CalculateLayout() 
{
    // 반응형 필요시
}

class MainWindow : public BaseWindow<MainWindow>
{
	HANDLE hTimer;
	BOOL Initialize();

    Scene MainScene;

	void OnSize(WPARAM wParam, LPARAM lParam);
	void OnPaint(WPARAM wParam, LPARAM lParam);
	void OnTimer(WPARAM wParam, LPARAM lParam);
	void OnCreate(WPARAM wParam, LPARAM lParam);
	void OnDestroy(WPARAM wParam, LPARAM lParam);

	LPCWSTR ClassName() const {return L"Vector Dot Product";}

    public:
	MainWindow() : hTimer(NULL)
	{

	}

	void WaitTimer();
	LRESULT HandleMessage(UINT uMsg, WPARAM wParam, LPARAM lParam);
};

int APIENTRY wWinMain(HINSTANCE hInst, HINSTANCE, PWSTR, int nCmdShow)
{
	MainWindow win;

	if(!win.Create(L"투영 벡터"))
	{
		return 0;
	}

	ShowWindow(win.Window(), nCmdShow);

	MSG msg;
	while(msg.message != WM_QUIT)
	{
		if(PeekMessage(&msg, nullptr, 0,0, PM_REMOVE))
		{
			TranslateMessage(&msg);
			DispatchMessage(&msg);
			continue;
		}

        InputManager::GetInstance()->Update();
		win.WaitTimer();
	}

	return 0;
}

LRESULT MainWindow::HandleMessage(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	switch(uMsg)
	{
		case WM_CREATE:
            if(!Initialize() || !MainScene.Initialize())
            {
                return -1;
            }
			OnCreate(wParam, lParam);
			return 0;

        case WM_ERASEBKGND:
            return 1;
		
        case WM_SIZE:
            OnSize(wParam, lParam);
            return 0;

		case WM_PAINT:
        case WM_DISPLAYCHANGE:
			OnPaint(wParam, lParam);
			return 0;

		case WM_DESTROY:
			OnDestroy(wParam, lParam);
			return 0;

		default:
			return DefWindowProc(hWnd, uMsg, wParam, lParam);
	}
}

BOOL MainWindow::Initialize()
{
	hTimer = CreateWaitableTimer(NULL, FALSE, NULL);
	if(hTimer == NULL)
	{
		return FALSE;
	}

	LARGE_INTEGER li = {0, 0};
	if(!SetWaitableTimer(hTimer, &li, (1000/60), NULL, NULL, FALSE))
	{
		CloseHandle(hTimer);
		hTimer = NULL;
		return FALSE;
	}

	InputManager::GetInstance()->Initialize(hWnd);

	return TRUE;
}

void MainWindow::WaitTimer()
{
	if(MsgWaitForMultipleObjects(1, &hTimer, FALSE, INFINITE, QS_ALLINPUT) == WAIT_OBJECT_0)
	{
        MainScene.Update();
		InvalidateRect(hWnd, NULL, FALSE);
	}
}

void MainWindow::OnCreate(WPARAM wParam, LPARAM lParam)
{

}

void MainWindow::OnDestroy(WPARAM wParam, LPARAM lParam)
{
	if(hTimer)
    {
        CloseHandle(hTimer);
    }
    MainScene.CleanUp();
	PostQuitMessage(0);
}

void MainWindow::OnPaint(WPARAM wParam, LPARAM lParam)
{
	PAINTSTRUCT ps;
	HDC hdc = BeginPaint(hWnd, &ps);
    MainScene.Render(hWnd, hdc);
	EndPaint(hWnd, &ps);
}

void MainWindow::OnSize(WPARAM wParam, LPARAM lParam)
{
    MainScene.Resize((int)(short)LOWORD(lParam), (int)(short)HIWORD(lParam));
    InvalidateRect(hWnd, NULL, FALSE);
}
