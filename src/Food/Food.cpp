#include "Food.h"

Food::Food(Position pos) : GameObject(RenderColor(255, 0, 0, 255), pos){}

bool Food::isBeingEaten(SnakeHead& snakeHead) const
{
	const Position headPos = snakeHead.getPosition();
	return m_pos.x == headPos.x && m_pos.y == headPos.y;
}