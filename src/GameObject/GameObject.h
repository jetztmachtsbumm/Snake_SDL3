#pragma once

#include "../RenderColor/RenderColor.h"
#include "Position.h"

#include "SDL3/SDL.h"

class GameObject
{
public:
	GameObject(RenderColor initColor, Position initPos);
	virtual void render(SDL_Renderer* renderer) const;
protected:
	RenderColor m_renderColor;
	Position m_pos;
};