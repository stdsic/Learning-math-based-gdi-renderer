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

HSV LightHSVColor;
Color LightColor;
Vector2 LightPosition, CirclePosition;

void Scene::Update()
{
	static float Duration = 20.f,
                 DeltaSeconds =  1.f / 60.f,
                 ElapsedTime = 0.f,
                 LightDistance = 200.f;

	ElapsedTime += DeltaSeconds;
	ElapsedTime = Math::FMOD(ElapsedTime, Duration);

	float fRadian = (ElapsedTime / Duration) * Math::TAU;
	float normSin = (sin(fRadian) + 1) * 0.5f;
    Math::Lerp(0.f, 360.f, normSin);

	float sinf = 0.f, cosf = 0.f;
	Math::GetSinCosRad(sinf, cosf, fRadian);
	LightPosition = Vector2(cosf, sinf) * LightDistance;
	
	LightHSVColor.H = fRadian * Math::InvPI * 0.5f;
	LightColor = LightHSVColor.ToColor();
}

void Scene::RenderScene(HWND hWnd, HDC hdc)
{
    static std::vector<Vector2> Light, Circle;
	static float LightRadius = 10.f, CircleRadius = 50.f;

    RECT crt;
    GetClientRect(hWnd, &crt);

	if(Light.empty())
	{
		for(float x = -LightRadius; x <= LightRadius; x++)
		{
			for(float y = -LightRadius; y <= LightRadius; y++)
			{
				Vector2 target(x , y);
				float sizeSquared = x * x + y * y;
				float rr = LightRadius * LightRadius;
				if(sizeSquared < rr)
				{
					Light.push_back(target);
				}
			}
		}
	}

	if(Circle.empty())
	{
		for(float x = -CircleRadius; x <= CircleRadius; x++)
		{
			for(float y = -CircleRadius; y <= CircleRadius; y++)
			{
				Vector2 target(x, y);
				float sizeSquared = x * x + y * y;
				float rr = CircleRadius * CircleRadius;
				if(sizeSquared < rr)
				{
					Circle.push_back(target);
				}
			}
		}
	}

	// 광원 그리기
	static float LightLineLength = 50.f;
    WindowsUtility::DrawLine(hdc, LightPosition + Vector2(crt.right / 2, crt.bottom / 2), LightPosition - LightPosition.GetNormalize() * LightLineLength + Vector2(crt.right / 2, crt.bottom / 2));

	for (auto const& v : Light)
	{
        Vector2 ptLight = v + LightPosition + Vector2(crt.right / 2, crt.bottom / 2);
        SetPixel(hdc, ptLight.x, ptLight.y, LightColor.ToColorRef());
	}

	// 광원을 받는 구체의 모든 픽셀에 N dot L을 계산해 음영을 산출하고 이를 최종 색상에 반영한다.
	for (auto const& v : Circle)
	{
        Vector2 n = (v - CirclePosition).GetNormalize();
        Vector2 l = (LightPosition - v).GetNormalize();
        float Shading = Math::CLAMP(0.f, 1.f, n.Dot(l));

        Vector2 ptCircle = v + Vector2(crt.right / 2, crt.bottom / 2);
        SetPixel(hdc, ptCircle.x, ptCircle.y, (LightColor * Shading).ToColorRef());
	}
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

	if(!win.Create(L"내적을 이용한 조명 효과"))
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
