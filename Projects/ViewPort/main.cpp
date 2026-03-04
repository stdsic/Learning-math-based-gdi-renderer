#include "Headers.h"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Wunused-parameter"

class Scene : public GraphicsScene
{
    static const int nObjects = 1;
    Object *Objects[nObjects];
    HBITMAP hCameraBitmap;

    CameraObject MainCamera;

	BOOL CreateDeviceIndependentResources() { return TRUE; }
	BOOL CreateDeviceDependentResources();
	void DiscardDeviceIndependentResources() { }
	void DiscardDeviceDependentResources();

public:
    Scene() : hCameraBitmap(NULL)
    {
        for(int i=0; i<nObjects; i++)
        {
            Objects[i] = new Object(Object::Rectangle);
        }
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

        if(hCameraBitmap != NULL)
        {
            DeleteObject(hCameraBitmap);
        }
    }

public:
    void Update();
	void RenderScene(HWND hWnd, HDC hdc);
    void CalculateLayout();

public:
    CameraObject& GetMainCamera() { return MainCamera; }
    const CameraObject& GetMainCamera() const { return MainCamera; }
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
    static float Speed = 200.f;
    static float Delta = 1.f / 60.f;
    static float MinDistance = 1.f;
    static float LerpSpeed = 2.f;

    Object* User = Objects[0]; 
    TransformComponent& UserTransform = User->GetTransform();
    UserTransform.AddPosition(Vector2(InputManager::GetInstance()->GetXAxis(), InputManager::GetInstance()->GetYAxis()).GetNormalize() * Speed * Delta);

    TransformComponent& CameraTransform = MainCamera.GetTransform(); 
    Vector2 UserPosition = UserTransform.GetPosition();
    Vector2 CameraPosition = CameraTransform.GetPosition();

    if((UserPosition - CameraPosition).Squared() < MinDistance * MinDistance)
    {
        CameraTransform.SetPosition(UserPosition);
    }
    else
    {
        float Ratio = Math::CLAMP(0.1f, 1.f, LerpSpeed * Delta);
        Vector2 NewCameraPosition = CameraPosition + (UserPosition - CameraPosition) * Ratio;
        CameraTransform.SetPosition(NewCameraPosition);
    }
}

void Scene::RenderScene(HWND hWnd, HDC hdc)
{
    RECT crt;
    GetClientRect(hWnd, &crt);

    int ViewWidth = crt.right - crt.left;
    int ViewHeight = crt.bottom - crt.top;

    HDC hMemDC = CreateCompatibleDC(hdc);
    if(hCameraBitmap == NULL)
    {
        hCameraBitmap = CreateCompatibleBitmap(hdc, ViewWidth, ViewHeight);
    }
    HGDIOBJ hOld = SelectObject(hMemDC, hCameraBitmap);
    FillRect(hMemDC, &crt, GetSysColorBrush(COLOR_WINDOW));
    
    for(int i=0; i<ViewHeight; i+= 25)
    {
        WindowsUtility::DrawLine(hMemDC, Vector2(0, i), Vector2(ViewWidth, i));
    }

    for(int i=0; i<ViewWidth; i+= 25)
    {
        WindowsUtility::DrawLine(hMemDC, Vector2(i, 0), Vector2(i, ViewHeight));
    }

    Object *User = Objects[0];
    Object::ShapeType MeshType = User->GetShapeType();
    if(MeshType == Object::Rectangle)
    {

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

        // 여기서 변환 추가
        // 행렬 및 벡터 설계 수정 필요

        // 1. 플레이어 이동
        // 2. 화면 중앙에 카메라 고정
        for(size_t vi = 0; vi < VertexCount; vi++)
        {
            Vertices[vi].Position = UserPosition + Length * RawVertices[vi].Position;
        }

        for(size_t ti = 0; ti < TriangleCount; ti++)
        {
            size_t bi = ti * 3;
            WindowsUtility::DrawLine(hMemDC, Vertices[Indices[bi]].Position, Vertices[Indices[bi + 1]].Position);
            WindowsUtility::DrawLine(hMemDC, Vertices[Indices[bi]].Position, Vertices[Indices[bi + 2]].Position);
            WindowsUtility::DrawLine(hMemDC, Vertices[Indices[bi + 1]].Position, Vertices[Indices[bi + 2]].Position);
        }

        BITMAP bmp;
        GetObject(hCameraBitmap, sizeof(BITMAP), &bmp);

        // StretchBlt(hdc, CameraPosition.x, CameraPosition.y, bmp.bmWidth, bmp.bmHeight, hMemDC, 0, 0, bmp.bmWidth, bmp.bmHeight, SRCCOPY);

        SelectObject(hMemDC, hOld);
        DeleteDC(hMemDC);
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

	LPCWSTR ClassName() const {return L"ViewPort";}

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

	if(!win.Create(L"사용자가 보는 공간"))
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
