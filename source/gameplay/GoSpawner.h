#pragma once
#include "motor/gameobject.h"
#include "motor/FilledRectangle.h"

//Include del sdl

#include <SDL3/SDL.h>

namespace exemple {

	class GoSpawner : public motoret::GameObject {
		float spawnTime, currentTime;
		SDL_FRect rectangle;
		SDL_FRect rectangle2;
		SDL_Color color;
		SDL_Color color2;
		SDL_Texture* texture;
		bool mostrar;

	public:
		GoSpawner(std::string id, float spawnTime);

		void Update() override;
		void RenderimGui() override;
		void Render() override;

		//Physics
		


		virtual bool IsCollidingWith(GameObject* other) override;
		virtual bool IsCollidingWith(SDL_FRect& other) override;
		virtual void HasCollidingWith(GameObject* other) override;
	};
}