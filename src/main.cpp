#include "main.h"

struct SDLState
{
	SDL_Window* window;
	SDL_Renderer* renderer;
};

int main(int argc, char* argv[])
{
	SDLState state;

	const int windowWidth = 1000;
	const int windowHeight = 1000;

	if (!initializeSDL(state, windowWidth, windowHeight))
	{
		return -1;
	}

	runGame(state.renderer, windowWidth, windowHeight);

	cleanup(state);
	return 0;
}

bool initializeSDL(SDLState& state, int windowWidth, int windowHeight)
{
	if (!SDL_Init(SDL_INIT_VIDEO))
	{
		handleError("Error initializing SDL3", state);
		return false;
	}

	state.window = SDL_CreateWindow("Snake", windowWidth, windowHeight, 0);

	if (!state.window)
	{
		handleError("Error creating window", state);
		return false;
	}

	state.renderer = SDL_CreateRenderer(state.window, nullptr);
	if (!state.renderer)
	{
		handleError("Error creating renderer", state);
		return false;
	}

	return true;
}

void runGame(SDL_Renderer* renderer, int windowWidth, int windowHeight)
{
	std::random_device rd;
	std::mt19937 gen(rd());
	std::uniform_int_distribution<int> dist(UP, RIGHT);

	Direction headDirection = (Direction)dist(gen);

	const double targetFrameTime = 1000.0 / 60.0;
	Uint64 perfFreq = SDL_GetPerformanceFrequency();

	Uint64 lastCounter = SDL_GetPerformanceCounter();
	double updateAccumulator = 0.0;

	float gameSpeed = 7.0;

	Game game = Game(renderer, &gameSpeed);

	bool running = true;
	while (running)
	{
		Uint64 frameStart = SDL_GetPerformanceCounter();
		double deltaTime = (double)(frameStart - lastCounter) * 1000.0 / perfFreq;
		lastCounter = frameStart;

		updateAccumulator += deltaTime;

		SDL_Event event;
		while (SDL_PollEvent(&event))
		{
			if (event.type == SDL_EVENT_QUIT)
				running = false;
		}

		const bool* keyboard = SDL_GetKeyboardState(NULL);

		if (keyboard[SDL_SCANCODE_W])
		{
			if(headDirection != DOWN) headDirection = UP;
		}
		else if (keyboard[SDL_SCANCODE_S])
		{
			if (headDirection != UP) headDirection = DOWN;
		}
		else if (keyboard[SDL_SCANCODE_A])
		{
			if (headDirection != RIGHT) headDirection = LEFT;
		}
		else if (keyboard[SDL_SCANCODE_D])
		{
			if (headDirection != LEFT) headDirection = RIGHT;
		}

		if (updateAccumulator >= gameSpeed * 100.0)
		{
			updateAccumulator -= gameSpeed * 100.0;
			game.update(headDirection);
		}

		Uint64 frameEnd = SDL_GetPerformanceCounter();
		double frameTime = (double)(frameEnd - frameStart) * 1000.0 / perfFreq;

		if (frameTime < targetFrameTime)
		{
			SDL_Delay((Uint32)(targetFrameTime - frameTime));
		}
	}
}

void handleError(const char* errorMsg, SDLState& state)
{
	SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Error", errorMsg, nullptr);
	cleanup(state);
}

void cleanup(SDLState& state)
{
	SDL_DestroyRenderer(state.renderer);
	SDL_DestroyWindow(state.window);
	SDL_Quit();
}