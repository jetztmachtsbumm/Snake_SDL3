#pragma once

#include "../RenderColor/RenderColor.h"

#include "../Snake/SnakeHead.h"
#include "../Food/Food.h"
#include "../Direction/Direction.h"

#include "SDL3/SDL.h"

#include <vector>

class Game
{
public:
	Game(SDL_Renderer* renderer, float* gameSpeed);

	void update(Direction headDirection);
private:
	SDL_Renderer* m_renderer;

	SnakeHead m_snakeHead;

	Uint8 m_newFoodCountdown = 10;
	std::vector<Food> m_food;

	float* m_gameSpeed;

	void renderGame();
	void drawGrid();
	void handleFoodSpawns();
	void handleFood();
	void renderFood();
	void handleHeadCollision();
};