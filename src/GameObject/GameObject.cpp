#include "GameObject.h"

GameObject::GameObject(RenderColor renderColor, Position initPos) : m_renderColor(renderColor), m_pos(initPos){}

void GameObject::render(SDL_Renderer* renderer) const
{
	const SDL_FRect rect = { m_pos.x + 1, m_pos.y + 1, 49, 49 };

	SDL_SetRenderDrawColor(renderer, m_renderColor.r, m_renderColor.g, m_renderColor.b, m_renderColor.a);
	SDL_RenderFillRect(renderer, &rect);
}