#pragma once

#include "../GameObject/GameObject.h"
#include "../Direction/Direction.h"

#include <random>

class SnakePart : public GameObject
{
public:
	SnakePart(RenderColor renderColor, Position initPos);
	SnakePart(Position initPos);

	void render(SDL_Renderer* renderer) const override;
	void move(Direction moveDir);
	void growSnake();

	bool collidesWithHead(SnakePart& snakeHead);

	~SnakePart();
protected:
	SnakePart* m_next = nullptr;
private:
	Direction m_moveDir;

	int generateRandomGreenColor();
};