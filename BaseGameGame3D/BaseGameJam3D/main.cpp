#include <iostream>
#include <memory>
#include <vector>
#include <string>
#include <algorithm>
#include <filesystem>

#include "raylib.h"
#include "raymath.h"

#include "LoopEngine/Global.h"
#include "LoopEngine/GameObject/GOComposite.h"
#include "LoopEngine/GameObject/GO3DModel.h"
#include "LoopEngine/GameObject/GOBackground.h"
#include "LoopEngine/GameObject/GOButton.h"
#include "LoopEngine/GameObject/GOText.h"
#include "LoopEngine/GameObject/GO3DRenderer.h"
#include "LoopEngine/GameObject/GOCamera3D.h"
#include "GOGameDirector.h"
#include "GOMap.h"
#include "GOZombie.h"
#include "GOPatrouilleur.h"
#include "GOPlayer.h"
#include "GOCourseur.h"
#include "GOEclaireur.h"
#include "GOTourette.h"
#include "GOPlancher.h"
#include "GOMur.h"

using namespace std;

namespace fs = std::filesystem;

//permet de load les fichier lvl
vector<string> GetLevelFiles() {
    vector<string> levelFiles;
    string levelPath = "../level";

    if (fs::exists(levelPath) && fs::is_directory(levelPath)) {
        for (const auto& entry : fs::directory_iterator(levelPath)) {
            if (entry.path().extension() == ".lvl") {
                levelFiles.push_back(entry.path().filename().string());
            }
        }
    }

    // Sort alphabetically
    std::sort(levelFiles.begin(), levelFiles.end());

    // Limit to first 4
    if (levelFiles.size() > 4) {
        levelFiles.resize(4);
    }

    return levelFiles;
}

int main()
{
    shared_ptr<LE::Engine> engine = InitLoopEngine3D(1000, 1000, "Game Jam 3D 2025", 60);
    //auto root = engine->FindScene("TestScene");

    auto menuRoot = make_shared<LE::GOComposite>("MenuScene");
    auto levelSelectRoot = make_shared<LE::GOComposite>("LevelSelectScene");
    auto gameplayRoot = make_shared<LE::GOComposite>("GamePlayScene");
    auto gameOverRoot = make_shared<LE::GOComposite>("GameOverScene"); 

    engine->RegisterScene(menuRoot);
    engine->RegisterScene(levelSelectRoot);
    engine->RegisterScene(gameplayRoot);
    engine->RegisterScene(gameOverRoot);

    // ====== MENU SCENE ======

    menuRoot->AddNew<LE::GOBackground>("res/menu_background.png", "MenuBackground");

    menuRoot->AddNew<LE::GOText>(350, 200, "VOTRE TITRE", 48)->SetColor(WHITE);
    menuRoot->AddNew<LE::GOText>(420, 250, "Game jam 3D 2025", 24)->SetColor(WHITE);


    menuRoot->AddNew<LE::GOButton>(400, 400, 200, 50, "Choisir niveau", [engine]() {
        engine->SwitchScene("LevelSelectScene");
        }, "SelectLevelButton");

    menuRoot->AddNew<LE::GOButton>(400, 480, 200, 50, "Quitter", []() {
        CloseWindow();
        }, "QuitButton");

    menuRoot->AddNew<LE::GOText>(400, 640, "Par :", 20)->SetColor(WHITE);
    menuRoot->AddNew<LE::GOText>(400, 680, "Arslan Khaoua", 20)->SetColor(WHITE);
    menuRoot->AddNew<LE::GOText>(400, 710, "Nathan Sunol-Leroux", 20)->SetColor(WHITE);
    menuRoot->AddNew<LE::GOText>(400, 740, "Gee McGee", 20)->SetColor(WHITE);


	// ====== LEVEL SELECT SCENE ======
    
	levelSelectRoot->AddNew<LE::GOBackground>("res/level_background.png", "LevelSelectBackground");
	levelSelectRoot->AddNew<LE::GOText>(350, 200, "Choisir un niveau", 36)->SetColor(WHITE);

    levelSelectRoot->AddNew<LE::GOButton>(400, 800, 200, 50, "Retour", [engine]() {
        engine->SwitchScene("MenuScene");
        }, "ReturnToMenuButton");


    // ====== GAME SCENE ======

	/*gameplayRoot->AddNew<LE::GOBackground>("res/game_background.png", "GameBackground");

	gameplayRoot->AddNew<LE::GOText>(350, 200, "NIVEAU", 48)->SetColor(WHITE);*/

    auto root = engine->FindScene("GamePlayScene");
    auto map = root->AddNew<LE::GOMap>("../level/Level1.lvl", "Level1");
    std::shared_ptr<LE::GOCamera3D> cam = root->AddNew<LE::GOCamera3D>();

    // ACTEURS
    //auto player = root->AddNew<LE::GOPlayer>(Vector3{ 0.f, 0.f, 0.f });
    //auto patrouilleur = root->AddNew<LE::GOPatrouilleur>(Vector3{ 1.f, 0.f, 0.f });
	//auto zombie = root->AddNew<LE::GOZombie>(Vector3{ 2.f, 0.f, 0.f });
	//auto courseur = root->AddNew<LE::GOCourseur>(Vector3{ 3.f, 0.f, 0.f });
	//auto eclaireur = root->AddNew<LE::GOEclaireur>(Vector3{ 4.f, 0.f, 0.f });
	//auto tourette = root->AddNew<LE::GOTourette>(Vector3{ 5.f, 0.f, 0.f });
	//auto mur = root->AddNew<LE::GOMur>(Vector3{ 8.f, 0.f, 0.f });   
	//auto plancher = root->AddNew<LE::GOPlancher>(Vector3{ 10.f, 0.f, 0.f }); 




    // game director
    auto gameDirector = root->AddNew<LE::GOGameDirector>();
	gameDirector->SetMap(map);


    gameDirector->SetPlayer(map->GetPlayer());
    /*
    for (auto& enemy : map->GetEnemies()) {
        gameDirector->AddEnemy(enemy);
    }
    */


	root->AddGameObject2D(gameDirector);





    root->AddNew<LE::GO3DRenderer>("Coordinate", [](LE::GO3DRenderer& self) {
        DrawGrid(10, 1.f);
        DrawCoordinateSystem(LE::Zero3, 10.f);
        });
    


    /*const string modelBridgePath = "3D/bridge.obj"s;
    const string texelCheckerPath = "resources/texel_checker.png"s;
    const string diffuseBridgePath = "3D/bridge_diffuse.png"s;
    auto bridge = root->AddNew<LE::GO3DModel>("INCORRECTE", "INCORRECTE");
    bridge->SetPosition3D({ 0.f,0.f,0.f });
    bridge->SetScale({ 0.5f,0.5f,0.5f });*/


    // ====== GAME OVER SCENE ======

	gameOverRoot->AddNew<LE::GOBackground>("res/game_over_background.png", "GameOverBackground");

	gameOverRoot->AddNew<LE::GOText>(350, 200, "GAME OVER", 48)->SetColor(WHITE);
	gameOverRoot->AddNew<LE::GOText>(350, 300, "Vous avez perdu !", 24)->SetColor(WHITE);
    gameOverRoot->AddNew<LE::GOButton>(400, 400, 200, 50, "Recommencer", [engine]() {
		engine->SwitchScene("MenuScene");

		}, "ReturnToMenuButton");



    engine->SetLoadingCallback([engine, levelSelectRoot, gameplayRoot]
        {
            if (engine->GetCurrentActiveSceneName() == "LevelSelectScene") {
                vector<string> levelFiles = GetLevelFiles();


                if (levelFiles.empty()) {
                    levelSelectRoot->AddNew<LE::GOText>(350, 400, "Aucun niveau pr�sent.", 32)->SetColor(WHITE);
                }
                else {
                    int yPos = 400;
                    for (size_t i = 0; i < levelFiles.size(); i++) {
                        string levelName = levelFiles[i].substr(0, levelFiles[i].find_last_of('.'));
                        levelSelectRoot->AddNew<LE::GOButton>(400, yPos, 200, 50, levelName, [engine, levelName]() {
                            engine->SwitchScene("GamePlayScene");
                            }, "LevelButton_" + levelName);
                        yPos += 80;
                    }
                }
            }
			 
        
    });

    engine->SetDraw3DCallback(
        [&]
        {
            
        }
    );

    engine->SetLateUpdateCallback(
        [&]
        {
            if (engine->GetCurrentActiveSceneName() == "GamePlayScene")
            {
                engine->SetActiveCamera(cam);
            }
        }
    );

    engine->SetUnloadingCallback([&]
        {
        }
    );

    if (engine)
    {
        engine->SetClearColor(ORANGE);
        engine->StartGame("MenuScene");
    }
}