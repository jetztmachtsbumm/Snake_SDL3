#include "SnakePart.h"

SnakePart::SnakePart(RenderColor initColor, Position initPos) : GameObject(initColor, initPos){}

SnakePart::SnakePart(Position initPos) : GameObject(RenderColor(0, generateRandomGreenColor(), 0, 255), initPos){}

void SnakePart::render(SDL_Renderer* renderer) const
{
	GameObject::render(renderer);

	if (m_next != nullptr)
	{
		m_next->render(renderer);
	}
}

void SnakePart::move(Direction moveDir)
{
	if (m_next != nullptr)
	{
		m_next->move(m_moveDir);
	}

	m_moveDir = moveDir;

	switch (m_moveDir)
	{
		case UP:
			if (m_pos.y < 50)
			{
				m_pos.y = 950;
			}
			else
			{
				m_pos.y -= 50;
			}
			break;
		case DOWN:
			if (m_pos.y == 950)
			{
				m_pos.y = 0;
			}
			else
			{
				m_pos.y += 50;
			}
			break;
		case LEFT:
			if (m_pos.x < 50)
			{
				m_pos.x = 950;
			}
			else
			{
				m_pos.x -= 50;
			}
			break;
		case RIGHT:
			if (m_pos.x == 950)
			{
				m_pos.x = 0;
			}
			else
			{
				m_pos.x += 50;
			}
	}
}

void SnakePart::growSnake()
{
	if (m_next == nullptr)
	{
		Position newPartInitpos = m_pos;

		switch (m_moveDir)
		{
			case UP:
				newPartInitpos.y += 50;
				break;
			case DOWN:
				newPartInitpos.y -= 50;
				break;
			case LEFT:
				newPartInitpos.x += 50;
				break;
			case RIGHT:
				newPartInitpos.x -= 50;
				break;
		}

		m_next = new SnakePart(newPartInitpos);
	}
	else
	{
		m_next->growSnake();
	}
}

int SnakePart::generateRandomGreenColor()
{
	static std::mt19937 gen(std::random_device{}());
	static std::uniform_int_distribution<int> dist(150, 255);
	return dist(gen);
}

bool SnakePart::collidesWithHead(SnakePart& snakeHead)
{
	bool collides = m_pos.x == snakeHead.m_pos.x && m_pos.y == snakeHead.m_pos.y;

	if (m_next)
	{
		collides = collides || m_next->collidesWithHead(snakeHead);
	}

	return collides;
}

SnakePart::~SnakePart()
{
	if (m_next)
	{
		delete m_next;
		m_next = nullptr;
	}
}