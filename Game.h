#pragma once

#include "SDL.h"
#include "SDL_image.h"
#include <SDL_ttf.h>
#include <iostream>
#include <vector>
#include "CAutomaton.h"
#include "Editor.h"
#include <chrono>

const int FPS = 60;
const int FRAMEDELAY = 1000 / FPS;

const int SCREENWIDTH = 1280;
const int SCREENHEIGHT = 720;

class Game {
public:
	Game();
	~Game();

	bool init();
	void quit();

	void handleEvents();
	void update();
	void render();


	bool running() {
		return isRunning;
	}
private:
	bool isRunning{ false };
	bool isEditorMode{ false };

	bool isAutoUpdating{ false };
	int framesBetweenUpdates{ 3 };
	int frameCounter{};
	SDL_Window* window{ nullptr };
	SDL_Renderer* renderer{ nullptr };

	CAutomaton automaton;
	Editor editor;
	std::vector<std::string> measurements;
};