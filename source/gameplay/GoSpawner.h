#pragma once
#include "motor/gameobject.h"
#include "motor/FilledRectangle.h"

namespace exemple {

	class GoSpawner : public motoret::GameObject {
		float spawnTime, currentTime;
	public:
		GoSpawner(std::string id, float spawnTime);

		void Update() override;
		void RenderimGui() override;
	};
}