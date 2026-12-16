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
	, texture(nullptr)
	   
{
	texture = Motoret::GetInstance().LoadTesture("source/img/img.png");
}
 
void GoSpawner::Update() {
	currentTime += Motoret::GetInstance().GetDeltaTime();
	if (currentTime > spawnTime) {
		currentTime = 0;
		GoDestructor* Prueba1 = new GoDestructor("destructor", 5);
		Motoret::GetInstance().AddGameObject(Prueba1);
	}
	if (Motoret::GetInstance().CheckInput(SDL_EVENT_KEY_DOWN, SDLK_SPACE)) {
		GoDestructor* Prueba1 = new GoDestructor("destructor", 8);
		Motoret::GetInstance().AddGameObject(Prueba1);
	}
	if (Motoret::GetInstance().CheckInput(SDL_EVENT_KEY_DOWN, SDLK_F)) {
		mostrar = !mostrar;
	}
}

void GoSpawner::RenderimGui() {

	ImGui::Begin(GetID().c_str());

		ImGui::Text("Spawnejant en: %f", currentTime);

	ImGui::End();
}

void GoSpawner::Render() {

	//bool mostrar(false);
	motoret::Motoret::GetInstance().DrawFilledRectangle(color, &rectangle2);
	//motoret::Motoret::GetInstance().DrawSprite(texture, &rectangle);


	//Revisar luego
	/*
		if (Motoret::GetInstance().CheckInput(SDL_EVENT_KEY_DOWN, SDLK_F)) {
		mostrar = !mostrar;
		}
	*/
	if (mostrar == true) {
		motoret::Motoret::GetInstance().DrawFilledRectangle(color, &rectangle);
	}
}