#include "Game.h"
#include "TextureManager.h"
#include "imgui.h"
#include "backends/imgui_impl_sdl2.h"
#include "backends/imgui_impl_opengl2.h"
#include <fstream>
#include <chrono>
#include <time.h>
Game::Game() {

}
Game::~Game() {

}

bool Game::init()
{
	if (SDL_Init(SDL_INIT_EVERYTHING) != 0) {
		std::cout << "SDL_Init Error: " << SDL_GetError() << std::endl;
		return false;
	}

	window = SDL_CreateWindow("Cellular Automaton", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, SCREENWIDTH, SCREENHEIGHT, SDL_WINDOW_SHOWN);
	if (window == nullptr) {
		std::cout << "SDL_CreateWindow Error: " << SDL_GetError() << std::endl;
		return false;
	}

	SDL_SetHint(SDL_HINT_RENDER_DRIVER, "opengl");
	renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
	if (renderer == nullptr) {
		std::cout << "SDL_CreateRenderer Error: " << SDL_GetError() << std::endl;
		return false;
	}

	SDL_RendererInfo rendererInfo;
	SDL_GetRendererInfo(renderer, &rendererInfo);

	std::cout << "Renderer being used:" << rendererInfo.name << "\n";

	ImGui::CreateContext();
	ImGuiIO& io = ImGui::GetIO();
	io.WantCaptureMouse = true;
	io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
	io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;

	ImGui_ImplSDL2_InitForOpenGL(window, SDL_GL_GetCurrentContext());
	ImGui_ImplOpenGL2_Init();

	automaton = CAutomaton(renderer);
	editor = Editor(&automaton);


	return isRunning = true;
}

void Game::handleEvents()
{
	SDL_Event event;
	SDL_PollEvent(&event);

	switch (event.type) {
	case SDL_QUIT:
		automaton.SaveGridToFile();
		isRunning = false;
		break;
	case SDL_KEYUP:
		switch (event.key.keysym.scancode)
		{
		case SDL_SCANCODE_SPACE:
			isAutoUpdating = !isAutoUpdating;
			break;
		case SDL_SCANCODE_RIGHT:
			automaton.Update();
			break;
		case SDL_SCANCODE_R:
			automaton.ToggleRenderGridLines();
			break;
		case SDL_SCANCODE_E:
			isEditorMode = !isEditorMode;
			automaton.SetEditorMode(isEditorMode);
			break;
		}
		break;
	case SDL_MOUSEBUTTONDOWN:
		if (isEditorMode and ImGui::GetIO().WantCaptureMouse) break;
		automaton.MouseDown(event);
		break;
	case SDL_MOUSEBUTTONUP:
		if (isEditorMode and ImGui::GetIO().WantCaptureMouse) break;
		automaton.MouseUp(event);
		break;
	case SDL_MOUSEMOTION:
		if (isEditorMode and ImGui::GetIO().WantCaptureMouse) break;
		automaton.MouseMotion(event);
		break;
	case SDL_MOUSEWHEEL:
		automaton.MouseWheel(event);
		break;
	default:
		break;
	}

	if(isEditorMode) ImGui_ImplSDL2_ProcessEvent(&event);
}

void Game::update()
{
	if (!isAutoUpdating) return;
	
	if (measurements.size() < 1200)
	{
		auto startTime = std::chrono::high_resolution_clock::now();
		automaton.Update();
		auto endTime = std::chrono::high_resolution_clock::now();
		std::chrono::nanoseconds durationNano = endTime - startTime;
		std::chrono::microseconds durationMicro = std::chrono::duration_cast<std::chrono::microseconds>(durationNano);
		measurements.push_back(std::to_string(durationMicro.count()));

		frameCounter = 0;
	}
	else
	{
		isAutoUpdating = false;
		auto currentTime = std::chrono::system_clock::now();
		std::time_t currentTime_c = std::chrono::system_clock::to_time_t(currentTime);
		std::tm currentTime_tm{};
		localtime_s(&currentTime_tm,&currentTime_c);
		char buffer[16];
		strftime(buffer, sizeof buffer, "%H%M%S_%d%m%Y", &currentTime_tm);

		auto time = std::string(&buffer[0], 15);
		std::string fileName = "assets/Measurements/measurement" + time + ".txt";
		std::ofstream outputFile{ fileName };
		std::ostream_iterator<std::string> output_iterator(outputFile, "\n");
		std::copy(std::begin(measurements), std::end(measurements), output_iterator);
	}
}

void Game::render()
{
	if (isEditorMode)
	{
		ImGui_ImplOpenGL2_NewFrame();
		ImGui_ImplSDL2_NewFrame();
		ImGui::NewFrame();
	}

	SDL_SetRenderDrawColor(renderer, 80, 80, 80, 255);
	SDL_RenderClear(renderer);

	automaton.Render();
	
	if (isEditorMode)
	{
		editor.Render();
		ImGui::Render();
		ImGui_ImplOpenGL2_RenderDrawData(ImGui::GetDrawData());
	}


	SDL_RenderPresent(renderer);
}



void Game::quit() {
	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
	SDL_Quit();
	ImGui_ImplOpenGL2_Shutdown();
	ImGui_ImplSDL2_Shutdown();
	ImGui::DestroyContext();
}
