#ifndef __GRAPHICSSCENE_H_
#define __GRAPHICSSCENE_H_
#include <windows.h>
#include "CameraObject.h"

class GraphicsScene 
{
protected:
    float           fScaleX;
    float           fScaleY;
    void            *pRaster;
    HBITMAP         hBitmap;
    CameraObject    MainCamera;

public:
    GraphicsScene() : fScaleX(1.f), fScaleY(1.f)
    {

    }

    virtual ~GraphicsScene() 
    {

    }

protected:
    virtual BOOL    CreateDeviceIndependentResources() = 0;
    virtual BOOL    CreateDeviceDependentResources() = 0;
    virtual void    DiscardDeviceIndependentResources() = 0;
    virtual void    DiscardDeviceDependentResources() = 0;
    virtual void    CalculateLayout() = 0;
    virtual void    RenderScene(HWND hWnd, HDC hdc) = 0;

protected:
    BOOL CreateGraphicsResources()
    {
        CreateDeviceDependentResources();
        CreateDeviceIndependentResources();
        return TRUE;
    }

    template <class T>
    T PixelToDipX(T pixels) const
    {
        return static_cast<T>(pixels / fScaleX);
    }

    template <class T>
    T PixelToDipY(T pixels) const
    {
        return static_cast<T>(pixels / fScaleY);
    }

public:
    BOOL Initialize();
    void Render(HWND hWnd, HDC hdc);
    void Resize(int w, int h);
    void CleanUp();

public:
    CameraObject& GetMainCamera() { return MainCamera; }
    const CameraObject& GetMainCamera() const { return MainCamera; }
};

inline BOOL GraphicsScene::Initialize()
{
    return TRUE;
}

inline void GraphicsScene::Render(HWND hWnd, HDC hdc)
{
    RECT crt;
    GetClientRect(hWnd, &crt);

    if(hBitmap == NULL)
    {
        BITMAPINFO bmi;
        memset(&bmi, 0, sizeof(BITMAPINFO));
        bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bmi.bmiHeader.biPlanes = 1;
        bmi.bmiHeader.biBitCount = 32;
        bmi.bmiHeader.biWidth = crt.right;
        bmi.bmiHeader.biHeight = -crt.bottom;
        bmi.bmiHeader.biCompression = BI_RGB;

        hBitmap = CreateDIBSection(hdc, &bmi, DIB_RGB_COLORS, &pRaster, NULL, 0);
    }

    HDC hMemDC = CreateCompatibleDC(hdc);
    HGDIOBJ hOld = SelectObject(hMemDC, hBitmap);
    FillRect(hMemDC, &crt, GetSysColorBrush(COLOR_WINDOW));

    RenderScene(hWnd, hMemDC);

    BITMAP bmp;
    GetObject(hBitmap, sizeof(BITMAP), &bmp);
    BitBlt(hdc, 0, 0, bmp.bmWidth, bmp.bmHeight, hMemDC, 0,0, SRCCOPY);

    SelectObject(hdc, hOld);
    DeleteDC(hMemDC);
}

inline void GraphicsScene::Resize(int w, int h)
{
    (void)w;
    (void)h;

    if(hBitmap)
    {
        DeleteObject(hBitmap);
        hBitmap = NULL;
    }

    CalculateLayout();
}

inline void GraphicsScene::CleanUp()
{
    DiscardDeviceDependentResources();
    DiscardDeviceIndependentResources();

    if(hBitmap)
    {
        DeleteObject(hBitmap);
    }
}

#endif
