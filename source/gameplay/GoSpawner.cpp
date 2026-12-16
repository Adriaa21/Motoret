#include <motor/motor.h>
#include "GoSpawner.h"
#include "gameplay/godestructor.h"
#include "imgui.h"

using namespace exemple;
using namespace motoret;

GoSpawner::GoSpawner(std:: string id, float spawnTime)
	: motoret::GameObject(id)
	, spawnTime(spawnTime)
	, currentTime(0)
	, mostrar(false)
	, rectangle{ 100, 100, 400, 200 }
	, rectangle2{ 300, 500, 300, 400}
	, color{ 0, 0, 255, 255 }
	, color2{ 0, 0, 100, 100 }
	, texture(nullptr)
	   
{
	texture = Motoret::GetInstance().LoadTesture("source/img/img.png");
}
 
void GoSpawner::Update() {
	//Spawner
	currentTime += Motoret::GetInstance().GetDeltaTime();
	if (currentTime > spawnTime) {
		currentTime = 0;
		GoDestructor* Prueba1 = new GoDestructor("destructor", 5);
		Motoret::GetInstance().AddGameObject(Prueba1);
		
	}

	//Inputs
	if (Motoret::GetInstance().CheckInput(SDL_EVENT_KEY_DOWN, SDLK_SPACE)) {
		GoDestructor* Prueba1 = new GoDestructor("destructor", 8);
		Motoret::GetInstance().AddGameObject(Prueba1);
	}
	if (Motoret::GetInstance().CheckInput(SDL_EVENT_KEY_DOWN, SDLK_F)) {
		mostrar = !mostrar;
	}
	if (Motoret::GetInstance().CheckInput(SDL_EVENT_KEY_DOWN, SDLK_UP)) {
		rectangle.y -= 100 * Motoret::GetInstance().GetDeltaTime();
	}
	if (Motoret::GetInstance().CheckInput(SDL_EVENT_KEY_DOWN, SDLK_DOWN)) {
		rectangle.y += 100 * Motoret::GetInstance().GetDeltaTime();
	}
	if (Motoret::GetInstance().CheckInput(SDL_EVENT_KEY_DOWN, SDLK_LEFT)) {
		rectangle.x -= 100 * Motoret::GetInstance().GetDeltaTime();
	}
	if (Motoret::GetInstance().CheckInput(SDL_EVENT_KEY_DOWN, SDLK_RIGHT)) {
		rectangle.x += 100 * Motoret::GetInstance().GetDeltaTime();
	}
	if (Motoret::GetInstance().CheckInput(SDL_EVENT_KEY_DOWN, SDLK_E)) {
		rectangle.w += 100 * Motoret::GetInstance().GetDeltaTime();
	}
	if (Motoret::GetInstance().CheckInput(SDL_EVENT_KEY_DOWN, SDLK_W)) {
		rectangle.w -= 100 * Motoret::GetInstance().GetDeltaTime();
	}
	if (Motoret::GetInstance().CheckInput(SDL_EVENT_KEY_DOWN, SDLK_T)) {
		rectangle.h += 100 * Motoret::GetInstance().GetDeltaTime();
	}
	if (Motoret::GetInstance().CheckInput(SDL_EVENT_KEY_DOWN, SDLK_R)) {
		rectangle.h -= 100 * Motoret::GetInstance().GetDeltaTime();
		
	}
}

void GoSpawner::RenderimGui() {

	ImGui::Begin(GetID().c_str());

		ImGui::Text("Spawnejant en: %f", currentTime);

	ImGui::End();
}

void GoSpawner::Render() {


	//motoret::Motoret::GetInstance().DrawFilledRectangle(color, &rectangle2);
	motoret::Motoret::GetInstance().DrawSprite(texture, &rectangle2);
	motoret::Motoret::GetInstance().DrawFilledRectangle(color2, &rectangle);



	if (mostrar == true) {
		motoret::Motoret::GetInstance().DrawFilledRectangle(color, &rectangle);
	}
}


//Physics



bool GoSpawner::IsCollidingWith(GameObject* other)
{
	return other->IsCollidingWith(rectangle);
}

bool GoSpawner::IsCollidingWith(SDL_FRect& other)
{
	if (other.x + other.w < rectangle.x) return false;
	if (other.x > rectangle.x + rectangle.w) return false;
	if (other.y + other.h < rectangle.y) return false;
	if (other.y > rectangle.y + rectangle.h) return false;
	return true;
}

void GoSpawner::HasCollidingWith(GameObject* other)
{
	SDL_Log("%s ha xocat amb %s", GetID().c_str(), other->GetID().c_str());
	SDL_Log(" ha xocat amb");
}

