#include "SnakeHead.h"

SnakeHead::SnakeHead(RenderColor renderColor, Position initPos) : SnakePart(renderColor, initPos){}

void SnakeHead::handleCollisionsWithBody(float* gameSpeed)
{
	if (m_next && m_next->collidesWithHead(*this))
	{
		delete m_next;
		m_next = nullptr;
		m_pos = Position(500, 450);

		*gameSpeed = 7.0f;
	}
}

Position SnakeHead::getPosition()
{
	return m_pos;
}