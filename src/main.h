#pragma once

#include "Game/Game.h"

#include <SDL3/SDL_main.h>

struct SDLState;

int main(int argc, char* argv[]);

bool initializeSDL(SDLState& state, int windowWidth, int windowHeight);
void runGame(SDL_Renderer* renderer, int windowWidth, int windowHeight);
void handleError(const char* errorMsg, SDLState& state);
void cleanup(SDLState& state);