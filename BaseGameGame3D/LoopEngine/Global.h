#pragma once

#include <iostream>
#include <memory>
#include <cassert>

#include "raylib.h"

#include "LoopEngine/Engine.h"
#include "LoopEngine/ServiceLocator.h"
#include "LoopEngine/Logger.h"
#include "LoopEngine/RessourceManager.h"

std::shared_ptr<LE::Engine> InitLoopEngine(int InResolutionX = 800, int InResolutionY = 480, const string& InTitle = "Sans titre", int InTargetFPS = 60);
//Empty InTestSceneName means there will be no test scene
std::shared_ptr<LE::Engine> InitLoopEngine3D(int InResolutionX = 800, int InResolutionY = 480, const string& InTitle = "Sans titre", int InTargetFPS = 60, const std::string& InTestSceneName = "");

template<typename T>
T& GetService()
{
	//TODO: ajouter un test pour être certain que le service est dans la liste.
	std::shared_ptr<T> serv = service_locator.getService<T>();
	assert(serv != nullptr);
	return *serv;
}

LE::IEngineService& GetIEngine();
LE::ILoggerService& GetILogger();
LE::IRessourceManager& GetIRessourceManager();

//Designe pour remplacer LoadTexture de Raylib 
namespace LE
{
	Texture LoadTexture(std::string InPath, bool InShouldLoadNewInstance = false);
	Model LoadModel(std::string InPath, bool InShouldLoadNewInstance = false);
	Image LoadImage(std::string InPath, bool InShouldLoadNewInstance = false);

	const Vector2 X2{1.f,0.f};
	const Vector2 Y2{0.f,1.f};
	const Vector2 Zero2{0.f,0.f};
	const Vector2 One2{1.f,1.f};

	const Vector3 X3{ 1.f, 0.f, 0.f };
	const Vector3 Y3{ 0.f, 1.f, 0.f };
	const Vector3 Z3{ 0.f, 0.f, 1.f };
	const Vector3 Zero3{ 0.f, 0.f, 0.f};
	const Vector3 One3{ 1.f, 1.f, 1.f};

	Vector3 FormV3(const Vector2 InV2, float InZ);
}

void SendLateCommand(const std::function<void(LE::Engine&)>& InNewCommand);

float RadianToDegree(float InAngleRadian);
float DegreeToRadian(float InAngleDegree);
float GetRandomFloat(float InMin, float InMax);
float GetRandomFloat(Vector2 InMinMax);
Vector2 GetRandomVector(const Rectangle& InRectangle);

void DrawCoordinateSystem(const Vector3& InOrigin, float InScale);
void DrawCoordinateSystem(const Vector3& InOrigin, const Vector3& InScale);