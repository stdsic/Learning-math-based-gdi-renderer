#include "..\\include\\InputManager.h"

void InputManager::Initialize(HWND _hWnd)
{
	hWnd = _hWnd;
	States.resize(KEY_TYPE_COUNT, KeyState::None);
}

void InputManager::Update()
{
    BYTE keyboard[KEY_TYPE_COUNT] = {};
    if(GetKeyboardState(keyboard) == false)
    {
        return;
    }

    for(unsigned int key = 0; key < KEY_TYPE_COUNT; key++)
    {
        if(keyboard[key] & 0x80)
        {
            KeyState& state = States[key];

            if(state == KeyState::Press || state == KeyState::Down)
            {
                state = KeyState::Press;
            }
            else
            {
                state = KeyState::Down;
            }
        }
        else
        {
            KeyState& state = States[key];

            if(state == KeyState::Press || state == KeyState::Down)
            {
                state = KeyState::Up;
            }
            else
            {
                state = KeyState::None;
            }
        }
    }

    GetCursorPos(&Mouse);
    ScreenToClient(hWnd, &Mouse);
}
