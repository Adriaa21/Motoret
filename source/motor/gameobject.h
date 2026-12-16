#pragma once

#include <string>
#include <SDL3/SDL.h>

namespace motoret
{
	class GameObject
	{
		std::string _id;
	protected:
		GameObject(std::string id)
			: _id(id)
			{}
	public:
		//Funcions
		const std::string& GetID() const { return _id; }

		virtual void Update() {}
		virtual void RenderimGui() {}
		virtual void Render() {}

		virtual void OnAdded() {}
		virtual void OnRemoved() { delete this; }

		virtual ~GameObject() = default;

		//Physics
		



		virtual bool IsCollidingWith(GameObject* other) { return false; }
		virtual bool IsCollidingWith(SDL_FRect& other) { return false; }
		virtual void HasCollidingWith(GameObject* other) { }
	};
}

