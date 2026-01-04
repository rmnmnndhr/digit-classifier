#include "core/Engine.hpp"

Engine::Engine() : window(nullptr), renderer(nullptr), running(false) {}

Engine::~Engine() 
{
    ImPlot::DestroyContext();
    SDL_DestroyWindow(window);
    SDL_Quit();
}

bool Engine::init(const char* title, int width, int height) 
{
    if (SDL_Init(SDL_INIT_VIDEO) == 0) 
    {
        std::cerr << "SDL_Init Error: " << SDL_GetError() << std::endl;
        return false;
    }

    window = SDL_CreateWindow(title, width, height, SDL_WINDOW_MAXIMIZED);
    if (!window) 
    {
        std::cerr << "SDL_CreateWindow Error: " << SDL_GetError() << std::endl;
        return false;
    }


    this->renderer = &Renderer::getInstance(window);
    this->textureManager = new TextureManager();


    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;
    ImGui::StyleColorsDark();

    ImGui_ImplSDL3_InitForSDLRenderer(window, renderer->getRenderer());
    ImGui_ImplSDLRenderer3_Init(renderer->getRenderer());

    ImPlot::CreateContext();
    running = true;

    this->load();

    this->canvas = new Canvas(300, 250);
    return true;
}

void Engine::update()
{   

    Uint32 currentFrameTime = SDL_GetTicks();
    float dt = (currentFrameTime - this->lastFrameTime) / 1000.0f;
    this->lastFrameTime = currentFrameTime;

    //KEY PRESED AND MOUSE CLICKS

    InputManager::GetInstance().Update();
    


    SDL_Event event;
    while (SDL_PollEvent(&event)) 
    {
        ImGui_ImplSDL3_ProcessEvent(&event);

        if (event.type == SDL_EVENT_QUIT) 
        {
            running = false;
        }
    }


    //game

    this->canvas->update(dt);


}

void Engine::render()
{
    renderer->clear();
    //game
    ImGui_ImplSDLRenderer3_NewFrame();
    ImGui_ImplSDL3_NewFrame();
    ImGui::NewFrame();

    this->canvas->draw(this->renderer->getRenderer());

    ImGui::Render();
    ImGui_ImplSDLRenderer3_RenderDrawData(ImGui::GetDrawData(), this->renderer->getRenderer());

    renderer->present();

}

void Engine::run() 
{
    
    while (running) 
    {
        this->update();
        this->render();
    }
}



bool Engine::load()
{

    return true;
}
