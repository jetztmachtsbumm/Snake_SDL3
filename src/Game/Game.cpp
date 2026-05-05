#include "Game.h"

Game::Game(SDL_Renderer* renderer, float* gameSpeed) : m_renderer(renderer), m_snakeHead(SnakeHead(RenderColor(0, 100, 0, 255), Position(500, 450))), m_gameSpeed(gameSpeed){}

void Game::update(Direction headDirection)
{
	m_snakeHead.move(headDirection);
	handleFoodSpawns();
	handleFood();

	handleHeadCollision();

	renderGame();
}

void Game::renderGame()
{
	SDL_SetRenderDrawColor(m_renderer, 25, 25, 25, 255);
	SDL_RenderClear(m_renderer);

	drawGrid();

	m_snakeHead.render(m_renderer);

	renderFood();

	SDL_RenderPresent(m_renderer);
}

void Game::drawGrid()
{
	SDL_SetRenderDrawColor(m_renderer, 125, 125, 125, 255);

	const uint16_t windowSize = 1000;

	for (int x = 0; x <= windowSize; x += 50)
	{
		SDL_RenderLine(m_renderer, x, 0, x, windowSize);
	}

	for (int y = 0; y <= windowSize; y += 50)
	{
		SDL_RenderLine(m_renderer, 0, y, windowSize, y);
	}
}

void Game::handleFoodSpawns()
{
	if (m_newFoodCountdown == 0)
	{
		static std::mt19937 gen(std::random_device{}());
		static std::uniform_int_distribution<int> dist(0, 1000 / 50 - 1);

		int row = dist(gen) * 50;
		int col = dist(gen) * 50;

		m_food.emplace_back(Position(col, row));

		m_newFoodCountdown = 10;
		return;
	}

	m_newFoodCountdown--;
}

void Game::handleFood()
{
	for (auto it = m_food.begin(); it != m_food.end(); )
	{
		if (it->isBeingEaten(m_snakeHead))
		{
			m_snakeHead.growSnake();
			*m_gameSpeed -= 0.1f;
			it = m_food.erase(it);
		}
		else
		{
			++it;
		}
	}
}

void Game::renderFood()
{
	for (const Food& food : m_food)
	{
		food.render(m_renderer);
	}
}

void Game::handleHeadCollision()
{
	m_snakeHead.handleCollisionsWithBody(m_gameSpeed);
}