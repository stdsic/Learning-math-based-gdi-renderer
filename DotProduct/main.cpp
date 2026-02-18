#include "Headers.h"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Wunused-parameter"

class Ball : public Object 
{
    float rx, ry, x, y, dx, dy;

    public:
    Ball() : Object(100, 100, Object::Ellipse)
    {
        srand(GetTickCount());
        SetRadius(15, 15);
        dx = 5;
        dy = 6;
    }

    public:
    void Update()
    {

    }

    void Render(HWND hWnd, HDC hdc)
    {
        HPEN hPen = CreatePen(PS_SOLID, 3, RGB(255,140,0));
        HBRUSH hBrush = CreateSolidBrush(RGB(255,249,196));

        HPEN hOldPen = (HPEN)SelectObject(hdc, hPen);
        HBRUSH hOldBrush = (HBRUSH)SelectObject(hdc, hBrush);

        GetRadius(&rx, &ry);
        GetPosition(&x, &y);

        RECT crt;
        GetClientRect(hWnd, &crt);
        if(x <= rx || x >= crt.right - rx)
        {
            dx *= -1;
        }

        if(y <= ry || y >= crt.bottom - ry) 
        {
            dy *= -1;
        }

        ::Ellipse(hdc, (x + dx) - rx, (y + dy) - ry, (x + dx) + rx, (y + dy) + ry);
        SetPosition(x + dx, y + dy);


        DeleteObject(SelectObject(hdc, hOldPen));
        DeleteObject(SelectObject(hdc, hOldBrush));
    }
};

class Character : public Object
{
    HWND _hWnd;
    float rx, ry, x, y, Speed;

    public:
    Character() : Object(150, 150, Ellipse)
    {
        srand(GetTickCount());
        SetRadius(15, 15);
        Speed = 5.f;
    }

    public:
    void Update()
    {
        if(GetForegroundWindow() == _hWnd){
            Vector2 InputVector = Vector2(
                InputManager::GetInstance()->GetXAxis(),
                InputManager::GetInstance()->GetYAxis()
            ).GetNormalize();

            Vector2 DeltaPosition = InputVector * Speed;
            SetPosition(GetPosition() + DeltaPosition);
        }
    }

    void Render(HWND hWnd, HDC hdc)
    {
        _hWnd = hWnd;
        GetRadius(&rx, &ry);
        GetPosition(&x, &y);

        float cosf,
              sinf,
              Length,
              ViewAngle,
              FOV,
              HalfFOVCos;

        WCHAR Debug[128];

        FOV = 90.f;
        ViewAngle = 90.f;
        HalfFOVCos = cos(Math::Deg2Rad(FOV * 0.5f));
        Length = 200.f;

        StringCbPrintf(Debug, sizeof(Debug), L"FOV = %.4f", FOV);
        TextOut(hdc, 10,30, Debug, wcslen(Debug));

        StringCbPrintf(Debug, sizeof(Debug), L"HalfFOVCos = %.4f", HalfFOVCos);
        TextOut(hdc, 10,50, Debug, wcslen(Debug));

        Math::GetSinCos(sinf, cosf, ViewAngle);
        Vector2 ViewDirectionVector = Vector2(cosf, -sinf);
        Vector2 ViewDirectionPosition = GetPosition() + ViewDirectionVector * (Length * 0.4f);
        WindowsUtility::DrawLine(hdc, GetPosition(), ViewDirectionPosition);

        Math::GetSinCos(sinf, cosf, ViewAngle + FOV * 0.5f);
        WindowsUtility::DrawLine(hdc, GetPosition(), GetPosition() + Vector2(cosf, -sinf) * Length);

        Math::GetSinCos(sinf, cosf, ViewAngle - FOV * 0.5f);
        WindowsUtility::DrawLine(hdc, GetPosition(), GetPosition() + Vector2(cosf, -sinf) * Length);

        HPEN hPen = (HPEN)GetStockObject(BLACK_PEN), hOldPen;
        HBRUSH hBrush = (HBRUSH)GetStockObject(BLACK_BRUSH), hOldBrush;

        if(GetTarget() != NULL)
        {
            Object *Target = GetTarget();

            Vector2 TargetPosition = Target->GetPosition();
            Vector2 TargetVector = TargetPosition - GetPosition();
            Vector2 NormTargetVector = TargetVector.GetNormalize();

            Vector2 NormViewDirectionVector = ViewDirectionVector.GetNormalize();
            float dotValue = NormViewDirectionVector.Dot(NormTargetVector);

            StringCbPrintf(Debug, sizeof(Debug), L"dotValue = %.4f", dotValue);
            TextOut(hdc, 10,10, Debug, wcslen(Debug));

            if(dotValue >= HalfFOVCos)
            {
                hPen = CreatePen(PS_SOLID, 3, RGB(0,128,0));
                hBrush = CreateSolidBrush(RGB(204,255,153));
            }
            else
            {
                hPen = CreatePen(PS_SOLID, 3, RGB(128,128,128));
                hBrush = CreateSolidBrush(RGB(128,128,128));
            }

        }

        hOldPen = (HPEN)SelectObject(hdc, hPen);
        hOldBrush = (HBRUSH)SelectObject(hdc, hBrush);

        ::Ellipse(hdc, x - rx, y - ry, x + rx, y + ry);

        DeleteObject(SelectObject(hdc, hOldPen));
        DeleteObject(SelectObject(hdc, hOldBrush));
    }
};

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
        Objects[0] = new Ball();
        Objects[1] = new Character();
        Objects[1]->SetTarget(Objects[0]);
    }

    ~Scene()
    {
        for(int i=0; i<nObjects; i++)
        {
            delete Objects[i];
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

void Scene::Update()
{
    for(int i=0; i<nObjects; i++){
        Objects[i]->Update();
    }
}

void Scene::RenderScene(HWND hWnd, HDC hdc)
{
    RECT crt;
    GetClientRect(hWnd, &crt);
    FillRect(hdc, &crt, GetSysColorBrush(COLOR_WINDOW));

    for(int i=0; i<nObjects; i++){
        Objects[i]->Render(hWnd, hdc);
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

	if(!win.Create(L"벡터의 내적"))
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
