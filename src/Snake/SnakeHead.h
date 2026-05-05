#pragma once

#include "SnakePart.h"

class SnakeHead : public SnakePart
{
public:
	SnakeHead(RenderColor renderColor, Position initPos);

	void handleCollisionsWithBody(float* gameSpeed);

	Position getPosition();
};