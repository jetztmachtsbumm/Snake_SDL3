#pragma once

#include "../GameObject/GameObject.h"
#include "../Snake/SnakeHead.h"

class Food : public GameObject
{
public:
	Food(Position pos);

	bool isBeingEaten(SnakeHead& snakeHead) const;
};