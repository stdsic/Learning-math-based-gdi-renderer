#ifndef _INPUT_MANAGER_H_
#define _INPUT_MANAGER_H_

#include <windows.h>
#include <vector>

enum class KeyState
{
	None,
	Press,
	Down,
	Up,
	End
};

enum class KeyType
{
	LeftButton =	VK_LBUTTON,
	RightButton =	VK_RBUTTON,
	Up =			VK_UP,
	Down =			VK_DOWN,
	Left =			VK_LEFT,
	Right =			VK_RIGHT,
	SpaceBar =		VK_SPACE,
	W =				'W',
	S =				'S',
	A =				'A',
	D =				'D'
};

enum
{
	KEY_TYPE_COUNT = 256,
	KEY_STATE_COUNT = static_cast<int>(KeyState::End)
};

class InputManager
{
	private:
		InputManager() {;}

	public:
	static InputManager* GetInstance()
	{
		static InputManager s_Instance;
		return &s_Instance;
	}

	private:
		HWND hWnd;
		POINT Mouse;
        std::vector<KeyState> States;
		KeyState GetState(KeyType key) 
        { 
            return States[static_cast<unsigned char>(key)]; 
        }

	public:
		void Initialize(HWND _hWnd);
		void Update();

    public:
		bool GetButton(KeyType key) 
        {
            return GetState(key) == KeyState::Press;
        }

		bool GetButtonDown(KeyType key) 
        {
            return GetState(key) == KeyState::Down;
        }

		bool GetButtonUp(KeyType key) 
        {
            return GetState(key) == KeyState::Up;
        }

		POINT GetMousePos()
        {
            return Mouse;
        }

	public:
		float GetXAxis(void) const
		{
			bool isLeft = GetAsyncKeyState('A');
			bool isRight = GetAsyncKeyState('D');

			if(isLeft ^ isRight)
			{
				return isLeft ? -1.f : 1.f;
			}

			return 0.f;
		}

		float GetYAxis(void) const
		{
			bool isUp = GetAsyncKeyState('W');
			bool isDown = GetAsyncKeyState('S');

			if(isUp ^ isDown)
			{
				return isUp ? -1.f : 1.f;
			}

			return 0.f;
		}
};

#endif
