#pragma once
#include "motor/gameobject.h"
#include "motor/FilledRectangle.h"

//Include del sdl

#include <SDL3/SDL.h>

namespace exemple {

	class GoSpawner : public motoret::GameObject {
		float spawnTime, currentTime;
		SDL_FRect rectangle;
		SDL_Color color;

	public:
		GoSpawner(std::string id, float spawnTime);

		void Update() override;
		void RenderimGui() override;
		void Render() override;
	};
}