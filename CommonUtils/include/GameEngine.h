#ifndef __GAME_ENGINE_H_
#define __GAME_ENGINE_H_

class GameEngine
{
private:
    HWND _hMainWnd = NULL;
    BOOL _bSceneReady = FALSE;
    BOOL _bMeshReady = FALSE;
    BOOL _bTextureReady = FALSE;
    BOOL _bResourceReady = FALSE;
    BOOL _bInputInitialized = FALSE;
    BOOL _bAllInitialized = FALSE;
    BOOL _bOnResizeNotify = FALSE;

private:
    std::unique_ptr<BaseScene> _MainScene;
    SceneType _CurrentScene = SceneType::None;

private:
    InputManager _InputManager;

private:
    std::filesystem::path _ResourcePath;

private:
    std::unordered_map<std::wstring, Sprite*> _Sprites;
    std::unordered_map<std::wstring, TileMap*> _TileMaps;
    std::unordered_map<std::wstring, Texture*> _Textures;
    std::unordered_map<std::wstring, Flipbook*> _Flipbooks;

private:
    BOOL ChangeScene(SceneType NewSceneType);

public:
    GameEngine();
    ~GameEngine();

public:
    void SetOnResizeState(BOOL bTrue) { _bOnResizeNotify = bTrue; }
    BOOL GetOnResizeState() { return _bOnResizeNotify; }

public:
    std::unique_ptr<BaseScene>& GetCurrentScene() { return _MainScene; }
    const std::unique_ptr<BaseScene>& GetCurrentScene() const { return _MainScene; }

public:
    Sound* GetSound(const std::wstring& Hash) { return _Sounds[Hash]; }
    Sound* LoadSound(const std::wstring& Hash, const std::wstring& Path);

public:
    TileMap* GetTileMap(const std::wstring& Hash) { return _TileMaps[Hash]; }
    TileMap* CreateTileMap(const std::wstring& Hash);
    TileMap* LoadTileMap(const std::wstring& Hash, const std::wstring& Path);
    void SaveTileMap(const std::wstring& Hash, const std::wstring& Path);

public:
    const std::filesystem::path& GetResourcePath() { return _ResourcePath; }
    const std::filesystem::path& GetRelativePath() { return _ResourcePath.relative_path(); }
    const std::filesystem::path& GetCurrentFolder() { return std::filesystem::current_path(); }
    const std::filesystem::path& GetAbsolutePath() { return std::filesystem::absolute(_ResourcePath); }

public:
    // 확장용
    // Texture& CreateTexture(const std::wstring& Hash, const std::wstring& Path);
    // const Texture& CreateTexture(const std::wstring& Hash, const std::wstring& Path) const;
    // const Texture& GetTexture(const std::wstring& Hash) const { return *_Textures.at(Hash).get(); }

    Texture* GetTexture(const std::wstring& Hash) { return _Textures[Hash]; }
    Texture* LoadTexture(const std::wstring& Hash, const std::wstring& Path, int Transparent = RGB(255, 0, 255));

public:
    Flipbook* GetFlipbook(const std::wstring& Hash) { return _Flipbooks[Hash]; }
    Flipbook* CreateFlipbook(const std::wstring& Hash);

public:
    Sprite* GetSprite(const std::wstring& Hash) { return _Sprites[Hash]; }
    Sprite* CreateSprite(const std::wstring& Hash, Texture* texture, int x = 0, int y = 0, int cx = 0, int cy = 0);

public:
    BOOL IsInputInitialized() const { return _bInputInitialized; }
    InputManager& GetInputManager() { return _InputManager; }
    const InputManager& GetInputManager() const { return _InputManager; }

public:
    void Update(float);
    void Render(HDC);

public:
    BOOL Initialize(HWND);
    BOOL LoadResources();
    BOOL IsInitialized() const { return _bAllInitialized; }
};

#endif
