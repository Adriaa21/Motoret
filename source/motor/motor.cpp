#include "motor.h"

using namespace motoret;

//El nostre motoret utilitzarà la implementació SDL3 amb Dear ImGui.

Motoret::Motoret()
    :_done(true),
    _deltaTime(0.0f),
    _window(nullptr),
    _renderer(nullptr),
    io(nullptr)
{
    _clearColor = ImVec4(0.45f, 0.55f, 0.60f, 1.00f);
}

Motoret& Motoret::GetInstance()
{
    static Motoret    instance; // Guaranteed to be destroyed.
    // Instantiated on first use.
    return instance;
}

Motoret::~Motoret()
{

}

// Dear ImGui: standalone example application for SDL3 + SDL_Renderer
// (SDL is a cross-platform general purpose library for handling windows, inputs, OpenGL/Vulkan/Metal graphics context creation, etc.)

// Learn about Dear ImGui:
// - FAQ                  https://dearimgui.com/faq
// - Getting Started      https://dearimgui.com/getting-started
// - Documentation        https://dearimgui.com/docs (same as your local docs/ folder).
// - Introduction, links and more at the top of imgui.cpp

// Important to understand: SDL_Renderer is an _optional_ component of SDL3.
// For a multi-platform app consider using e.g. SDL+DirectX on Windows and SDL+OpenGL on Linux/OSX.

int Motoret::Init()
{
    // Setup SDL
    // [If using SDL_MAIN_USE_CALLBACKS: all code below until the main loop starts would likely be your SDL_AppInit() function]
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD))
    {
        printf("Error: SDL_Init(): %s\n", SDL_GetError());
        return 1;
    }

    // Create window with SDL_Renderer graphics context
    float main_scale = SDL_GetDisplayContentScale(SDL_GetPrimaryDisplay());
    SDL_WindowFlags window_flags = SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIDDEN | SDL_WINDOW_HIGH_PIXEL_DENSITY;
    _window = SDL_CreateWindow("Dear ImGui SDL3+SDL_Renderer example", (int)(1280 * main_scale), (int)(800 * main_scale), window_flags);
    if (_window == nullptr)
    {
        printf("Error: SDL_CreateWindow(): %s\n", SDL_GetError());
        return 1;
    }

    _renderer = SDL_CreateRenderer(_window, nullptr);
    SDL_SetRenderVSync(_renderer, 1);
    if (_renderer == nullptr)
    {
        SDL_Log("Error: SDL_CreateRenderer(): %s\n", SDL_GetError());
        return 1;
    }
    SDL_SetWindowPosition(_window, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED);
    SDL_ShowWindow(_window);

    // Setup Dear ImGui context
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    io = &(ImGui::GetIO()); (void)io;
    io->ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;     // Enable Keyboard Controls
    io->ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;      // Enable Gamepad Controls

    // Setup Dear ImGui style
    ImGui::StyleColorsDark();
    //ImGui::StyleColorsLight();

    // Setup scaling
    ImGuiStyle& style = ImGui::GetStyle();
    style.ScaleAllSizes(main_scale);        // Bake a fixed style scale. (until we have a solution for dynamic style scaling, changing this requires resetting Style + calling this again)
    style.FontScaleDpi = main_scale;        // Set initial font scale. (in docking branch: using io.ConfigDpiScaleFonts=true automatically overrides this for every window depending on the current monitor)

    // Setup Platform/Renderer backends
    ImGui_ImplSDL3_InitForSDLRenderer(_window, _renderer);
    ImGui_ImplSDLRenderer3_Init(_renderer);

    // Load Fonts
    // - If fonts are not explicitly loaded, Dear ImGui will select an embedded font: either AddFontDefaultVector() or AddFontDefaultBitmap().
    //   This selection is based on (style.FontSizeBase * style.FontScaleMain * style.FontScaleDpi) reaching a small threshold.
    // - You can load multiple fonts and use ImGui::PushFont()/PopFont() to select them.
    // - If a file cannot be loaded, AddFont functions will return a nullptr. Please handle those errors in your code (e.g. use an assertion, display an error and quit).
    // - Read 'docs/FONTS.md' for more instructions and details.
    // - Use '#define IMGUI_ENABLE_FREETYPE' in your imconfig file to use FreeType for higher quality font rendering.
    // - Remember that in C/C++ if you want to include a backslash \ in a string literal you need to write a double backslash \\ !
    //style.FontSizeBase = 20.0f;
    //io.Fonts->AddFontDefaultVector();
    //io.Fonts->AddFontDefaultBitmap();
    //io.Fonts->AddFontFromFileTTF("c:\\Windows\\Fonts\\segoeui.ttf");
    //io.Fonts->AddFontFromFileTTF("../../misc/fonts/DroidSans.ttf");
    //io.Fonts->AddFontFromFileTTF("../../misc/fonts/Roboto-Medium.ttf");
    //io.Fonts->AddFontFromFileTTF("../../misc/fonts/Cousine-Regular.ttf");
    //ImFont* font = io.Fonts->AddFontFromFileTTF("c:\\Windows\\Fonts\\ArialUni.ttf");
    //IM_ASSERT(font != nullptr);

    _done = false;

    return 0;
}

void Motoret::Run()
{
    Uint64 lastTime = SDL_GetPerformanceCounter();

    //-------------------------------------------------
    // Motoret: afegir els gameObjects pendents
    //-------------------------------------------------
    std::vector<GameObject*> temp;
    temp = _gameObjectsToAdd;
    _gameObjectsToAdd.clear();
    for (auto const& gameObject : temp)
    {
        _gameObjects.push_back(gameObject);
    }

    while (!_done)
    {

        //-------------------------------------------------
        // Motoret: deltaTime
        //-------------------------------------------------
        
        Uint64 currentTime = SDL_GetPerformanceCounter();

        _deltaTime = (float)(currentTime - lastTime)
            / (float)SDL_GetPerformanceFrequency();

        lastTime = currentTime;
        




        // Poll and handle events (inputs, window resize, etc.)
        // You can read the io.WantCaptureMouse, io.WantCaptureKeyboard flags to tell if dear imgui wants to use your inputs.
        // - When io.WantCaptureMouse is true, do not dispatch mouse input data to your main application, or clear/overwrite your copy of the mouse data.
        // - When io.WantCaptureKeyboard is true, do not dispatch keyboard input data to your main application, or clear/overwrite your copy of the keyboard data.
        // Generally you may always pass all inputs to dear imgui, and hide them from your application based on those two flags.
        // [If using SDL_MAIN_USE_CALLBACKS: call ImGui_ImplSDL3_ProcessEvent() from your SDL_AppEvent() function]
        SDL_Event event;
        _inputEvents.clear();
        while (SDL_PollEvent(&event))
        {
            ImGui_ImplSDL3_ProcessEvent(&event);
            if (event.type == SDL_EVENT_QUIT)
                _done = true;
            if (event.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED && event.window.windowID == SDL_GetWindowID(_window))
                _done = true;

            

            //-------------------------------------------------
            // Motoret: Gestionem Inputs
            //-------------------------------------------------
            _inputEvents.push_back(event);
        }

        // [If using SDL_MAIN_USE_CALLBACKS: all code below would likely be your SDL_AppIterate() function]
        if (SDL_GetWindowFlags(_window) & SDL_WINDOW_MINIMIZED)
        {
            SDL_Delay(10);
            continue;
        }

        //-------------------------------------------------
        // Motoret: Update
        //-------------------------------------------------
        for (auto const& gameObject : _gameObjects)
        {
            gameObject->Update();
        }

        //-------------------------------------------------
        // Motoret: Physics
        //-------------------------------------------------
        //Cambiar para colliders
        /*
            for (int i = 0; i < _gameObjects.size(); i++)
        {
            for (int j = i+1; j < _gameObjects.size(); j++)
            {
                if (_gameObjects[i]->IsCollidingWith(_gameObjects[j]))
                {
                    _gameObjects[i]->HasCollidingWith(_gameObjects[j]);
                    _gameObjects[j]->HasCollidingWith(_gameObjects[i]);
                }
            }
        }
        */
        

        //-------------------------------------------------
        // Motoret: afegir i eliminar els gameObjects pendents
        //-------------------------------------------------
        temp = _gameObjectsToAdd;
        _gameObjectsToAdd.clear();
        for (auto const& gameObject : temp)
        {
            _gameObjects.push_back(gameObject);
            gameObject->OnAdded();
        }

        temp = _gameObjectsToRemove;
        _gameObjectsToRemove.clear();
        for (auto const& gameObject : temp)
        {
            _gameObjects.erase(std::remove(_gameObjects.begin(), _gameObjects.end(), gameObject));
            gameObject->OnRemoved();
        }


        // Start the Dear ImGui frame
        ImGui_ImplSDLRenderer3_NewFrame();
        ImGui_ImplSDL3_NewFrame();
        ImGui::NewFrame();

        //-------------------------------------------------
        // Motoret: Render Dear imGui
        //-------------------------------------------------
        for (auto const& gameObject : _gameObjects)
        {
            gameObject->RenderimGui();
        }

        ImGui::Render();
        SDL_SetRenderScale(_renderer, io->DisplayFramebufferScale.x, io->DisplayFramebufferScale.y);
        SDL_SetRenderDrawColorFloat(_renderer, _clearColor.x, _clearColor.y, _clearColor.z, _clearColor.w);
        SDL_RenderClear(_renderer);

        //-------------------------------------------------
        // Motoret: TODO: Render
        //-------------------------------------------------
        for (auto const& gameObject : _gameObjects)
        {
            gameObject->Render();
        }

        ImGui_ImplSDLRenderer3_RenderDrawData(ImGui::GetDrawData(), _renderer);
        SDL_RenderPresent(_renderer);
    }
}

void Motoret::Close()
{
    // Cleanup
    // [If using SDL_MAIN_USE_CALLBACKS: all code below would likely be your SDL_AppQuit() function]
    ImGui_ImplSDLRenderer3_Shutdown();
    ImGui_ImplSDL3_Shutdown();
    ImGui::DestroyContext();

    SDL_DestroyRenderer(_renderer);
    SDL_DestroyWindow(_window);
    SDL_Quit();


    //-------------------------------------------------
    // Motoret: TODO: Netejar
    //-------------------------------------------------
    for (const auto& it : _textures)
        SDL_DestroyTexture(it.second);
}

void Motoret::AddGameObject(GameObject* gameObject)
{
    _gameObjectsToAdd.push_back(gameObject);
}

GameObject* Motoret::RemoveGameObject(GameObject* gameObject)
{
    _gameObjectsToRemove.push_back(gameObject);
    return gameObject;
}

//Prueba mostrar deltatime
float Motoret::GetDeltaTime() const
{
    return _deltaTime;
}

// Pintar 
void Motoret::DrawFilledRectangle(const SDL_Color& color, const SDL_FRect* rect){

    SDL_SetRenderDrawColor(_renderer, color.r, color.g, color.b, color.a);
    SDL_RenderFillRect(_renderer, rect);
}

void Motoret::DrawSprite(const SDL_Texture* texture, const SDL_FRect* rect, const SDL_FRect* subSection)
{
    SDL_RenderTexture(_renderer, const_cast<SDL_Texture*>(texture), subSection, rect);
}

SDL_Texture* Motoret::LoadTesture(const std::string& path)
{
    auto textureIterator = _textures.find(path);
    if (textureIterator == _textures.end())
    {
        SDL_Texture* texture = nullptr;
        texture = IMG_LoadTexture(_renderer, path.c_str());
        if (texture == nullptr)
        {
            SDL_Log("Texture load error: %s", SDL_GetError());
        }
        _textures.emplace(path, texture);
    }

    return _textures[path];
}

bool Motoret::CheckInput(SDL_EventType type, SDL_Keycode code) {
    for (auto& event : _inputEvents) {
        if (event.type == type && event.key.key == code) {
            return true;
        }
    }

    return false;
}