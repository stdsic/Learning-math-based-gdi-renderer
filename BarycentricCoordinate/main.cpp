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

Vector2 CurrentPosition;
float CurrentScale = 100.f;
float CurrentDegree = 0.f;

void Scene::Update()
{
    static const float Speed = 100.f;
    static const float ScaleMin = 50.f;
    static const float ScaleMax = 200.f;
    static const float ScaleSpeed = 100.f;
    static const float RotateSpeed = 180.f;
    static const float DeltaSeconds = 1.f / 60.f;

    Vector2 InputVector = Vector2(InputManager::GetInstance()->GetXAxis(), InputManager::GetInstance()->GetYAxis()).GetNormalize();

    Vector2 DeltaPosition = InputVector * Speed * DeltaSeconds;

    CurrentPosition += DeltaPosition;
}

void Scene::RenderScene(HWND hWnd, HDC hdc)
{
    RECT crt;
    GetClientRect(hWnd, &crt);

    static const float SquareHalfSize = 0.5f;
    static const size_t VertexCount = 4;
    static const size_t TriangleCount = 2;

    static const std::array<Vertex2D, VertexCount> RawVertices =
    {
        Vertex2D(Vector2(-SquareHalfSize, -SquareHalfSize)),
        Vertex2D(Vector2(-SquareHalfSize, SquareHalfSize)),
        Vertex2D(Vector2(SquareHalfSize, SquareHalfSize)),
        Vertex2D(Vector2(SquareHalfSize, -SquareHalfSize))
    };

    static const std::array<size_t, TriangleCount * 3> Indices =
    {
      0, 1, 2,
      0, 2, 3
    };

    static std::vector<Vertex2D> Vertices(VertexCount);

    Vector2 Center = Vector2(crt.right / 2, crt.bottom / 2);
    Vector2 Length = Vector2(100, 100);
    for(size_t vi = 0; vi < VertexCount; vi++)
    {
        Vertices[vi].Position = Center + Length * RawVertices[vi].Position;
    }

    for(size_t ti = 0; ti < TriangleCount; ti++)
    {
        size_t bi = ti * 3;
        WindowsUtility::DrawLine(hdc, Vertices[Indices[bi]].Position, Vertices[Indices[bi + 1]].Position);
        WindowsUtility::DrawLine(hdc, Vertices[Indices[bi]].Position, Vertices[Indices[bi + 2]].Position);
        WindowsUtility::DrawLine(hdc, Vertices[Indices[bi + 1]].Position, Vertices[Indices[bi + 2]].Position);
    }

    for(size_t ti = 0; ti < TriangleCount; ti++)
    {
        size_t bi = ti * 3;
        std::array<Vertex2D, 3> tv = 
        {
            Vertices[Indices[bi]],
            Vertices[Indices[bi + 1]],
            Vertices[Indices[bi + 2]]
        };

        Vector2 Min(
                Math::MIN(Math::MIN(tv[0].Position.x, tv[1].Position.x), tv[2].Position.x),
                Math::MIN(Math::MIN(tv[0].Position.y, tv[1].Position.y), tv[2].Position.y)
                );
        Vector2 Max(
                Math::MAX(Math::MAX(tv[0].Position.x, tv[1].Position.x), tv[2].Position.x),
                Math::MAX(Math::MAX(tv[0].Position.y, tv[1].Position.y), tv[2].Position.y)
                );

        Vector2 u = tv[1].Position - tv[0].Position;
        Vector2 v = tv[2].Position - tv[0].Position;

        float udotv = u.Dot(v);
        float vdotv = v.Dot(v);
        float udotu = u.Dot(u);
        float deno = udotv * udotv - vdotv * udotu;

        if(fabs(deno) < 1e-6f)
        {
            continue;
        }

        float invdeno = 1.f / deno;

        for(int x = Min.x; x <= Max.x; x++) {
            for(int y = Min.y; y <= Max.y; y++) {
                Vector2 P = Vector2(x,y);
                Vector2 w = P - tv[0].Position;

                float wdotu = w.Dot(u);
                float wdotv = w.Dot(v);

                float s = (wdotv * udotv - wdotu * vdotv) * invdeno;
                float t = (wdotu * udotv - wdotv * udotu) * invdeno;
                float re = 1.f - s - t;

                if(((s >= 0.f) && (s <= 1.f)) && ((t >= 0.f) && (t <= 1.f)) && ((re >= 0.f) && (re <= 1.f)))
                {
                    SetPixel(hdc, x, y, RGB(0, 0, 255));
                }
            }
        }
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

	LPCWSTR ClassName() const {return L"Barycentric Coordinate";}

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

	if(!win.Create(L"무게중심좌표"))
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
