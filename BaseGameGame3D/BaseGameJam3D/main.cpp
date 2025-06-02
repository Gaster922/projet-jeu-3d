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
#include "LoopEngine/GameObject/GOSimpleTexture.h"
#include "GOGameDirector.h"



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

string selectedLevelFile = "";

// Fonction pour nettoyer la scène de jeu
void CleanupGameScene(shared_ptr<LE::Engine> engine) {
    auto gameplayRoot = engine->FindScene("GamePlayScene");
    if (gameplayRoot) {
        // Décharger tous les objets
        gameplayRoot->Unload();

        // Supprimer tous les composants
        auto components = gameplayRoot->GetComponents();
        for (auto& component : components) {
            gameplayRoot->RemoveGameObject2D(component);
        }
    }
}

void InitializeNewGame(shared_ptr<LE::Engine> engine, const string& levelFile) {
    CleanupGameScene(engine);

    auto gameplayRoot = engine->FindScene("GamePlayScene");
    if (!gameplayRoot) return;

    string levelPath = "../level/" + levelFile;
    auto map = gameplayRoot->AddNew<LE::GOMap>(levelPath, levelFile);

    auto background = gameplayRoot->AddNew<LE::GOBackground>(
        "../common/resources/space.png", "game"
    );
    background->SetScale(1.0f);
    background->SetPosition({ 600.f, 500.f });
    background->SetCollisionBox({ 1200.f, 1000.f });


    auto cam = gameplayRoot->AddNew<LE::GOCamera3D>();
    cam->SetMap(map);

    auto gameDirector = gameplayRoot->AddNew<LE::GOGameDirector>();
    gameDirector->SetMap(map);

    cam->SetTargetPlayer(map->GetPlayer());

    gameplayRoot->AddGameObject2D(gameDirector);

    gameplayRoot->AddNew<LE::GO3DRenderer>("Coordinate", [](LE::GO3DRenderer& self) {
        DrawGrid(10, 1.f);
        DrawCoordinateSystem(LE::Zero3, 10.f);
        });

    engine->SetActiveCamera(cam);
}


int main()
{
    shared_ptr<LE::Engine> engine = InitLoopEngine3D(1200, 1000, "Game Jam 3D 2025", 60);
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

    //menuRoot->AddNew<LE::GOBackground>("res/menu_background.png", "MenuBackground");

    //shared_ptr<LE::GOSimpleTexture> backgroundGameOver = make_shared<LE::GOSimpleTexture>("chemin/vers/votre/image.png", "backgroundImageGameOver");

    auto backgroundmenu = menuRoot->AddNew<LE::GOSimpleTexture>("../common/resources/GCg7ZVoW4AA5SQ9.png", "backgroundImageMenu");

    backgroundmenu->SetScale(1.0f);
    backgroundmenu->SetPosition({600.f, 500.f});
    backgroundmenu->SetCollisionBox({ 1200.f, 1000.f });

    menuRoot->AddNew<LE::GOText>(430, 200, "OEA MDT CDM", 48)->SetColor(WHITE);
    menuRoot->AddNew<LE::GOText>(520, 250, "Game jam 3D 2025", 24)->SetColor(WHITE);


    menuRoot->AddNew<LE::GOButton>(500, 400, 200, 50, "Choisir niveau", [engine]() {
        engine->SwitchScene("LevelSelectScene");
        }, "SelectLevelButton");

    menuRoot->AddNew<LE::GOButton>(500, 480, 200, 50, "Quitter", []() {
        CloseWindow();
        }, "QuitButton");

    menuRoot->AddNew<LE::GOText>(500, 640, "Par :", 20)->SetColor(WHITE);
    menuRoot->AddNew<LE::GOText>(500, 680, "Arslan Khaoua", 20)->SetColor(BROWN);
    menuRoot->AddNew<LE::GOText>(500, 710, "Nathan Sunol-Leroux", 20)->SetColor(RED);
    menuRoot->AddNew<LE::GOText>(500, 740, "Alexis Dupiot", 20)->SetColor(BLUE);
    menuRoot->AddNew<LE::GOText>(500, 780, "Mathis Leclerc", 20)->SetColor(PURPLE);


	// ====== LEVEL SELECT SCENE ======
    
	levelSelectRoot->AddNew<LE::GOBackground>("res/level_background.png", "LevelSelectBackground");
	levelSelectRoot->AddNew<LE::GOText>(470, 200, "Choisir un niveau", 36)->SetColor(WHITE);

    levelSelectRoot->AddNew<LE::GOButton>(500, 800, 200, 50, "Retour", [engine]() {
        engine->SwitchScene("MenuScene");
        }, "ReturnToMenuButton");

    auto backgroundlevelSelect = levelSelectRoot->AddNew<LE::GOSimpleTexture>("../common/resources/IMG_1421.png", "backgroundImagelevelSelect");

    backgroundlevelSelect->SetScale(1.0f);
    backgroundlevelSelect->SetPosition({ 600.f, 500.f });
    backgroundlevelSelect->SetCollisionBox({ 1200.f, 1000.f });


    // ====== GAME SCENE ======

    /*gameplayRoot->AddNew<LE::GOBackground>("res/game_background.png", "GameBackground");

    gameplayRoot->AddNew<LE::GOText>(350, 200, "NIVEAU", 48)->SetColor(WHITE);*/

    //   auto root = engine->FindScene("GamePlayScene");
    //   auto map = root->AddNew<LE::GOMap>("../level/Level1.lvl", "Level1");
    //   std::shared_ptr<LE::GOCamera3D> cam = root->AddNew<LE::GOCamera3D>();
    //   cam->SetMap(map);


    // game director
    //   auto gameDirector = root->AddNew<LE::GOGameDirector>();
    //   gameDirector->SetMap(map);

    //   cam->SetTargetPlayer(map->GetPlayer());

    //   root->AddGameObject2D(gameDirector);


    auto backgroundgameOver = gameOverRoot->AddNew<LE::GOSimpleTexture>("../common/resources/GG8p1lZbcAAjJjw.png", "backgroundImageGameOver");

    backgroundgameOver->SetScale(1.0f);
    backgroundgameOver->SetPosition({ 600.f, 500.f });
    backgroundgameOver->SetCollisionBox({ 1200.f, 1000.f });

    // ====== GAME OVER SCENE ======

    gameOverRoot->AddNew<LE::GOBackground>("res/game_over_background.png", "GameOverBackground");

    const float screenWidth_const = 1200.0f;
    const float screenHeight_const = 1000.0f;
    const float buttonWidth = 125.0f;
    const float buttonHeight = 50.0f;
    const float buttonMargin = 50.0f;
    gameOverRoot->AddNew<LE::GOButton>(buttonMargin, screenHeight_const - buttonHeight - buttonMargin, buttonWidth, buttonHeight, "Retour", [engine]() {
        engine->SwitchScene("MenuScene");
        }, "ReturnToMenuButton");


    engine->SetLoadingCallback([&]
    {
        if (engine->GetCurrentActiveSceneName() == "LevelSelectScene") {
            auto levelSelectScene = engine->FindScene("LevelSelectScene");
            if (levelSelectScene) {
                auto components = levelSelectScene->GetComponents();
                vector<shared_ptr<LE::GameObject>> toRemove;

                for (auto& component : components) {
                    if (component->GetName().find("LevelButton_") == 0) {
                        toRemove.push_back(component);
                    }
                }

                for (auto& component : toRemove) {
                    levelSelectScene->RemoveGameObject2D(component);
                }
            }

            vector<string> levelFiles = GetLevelFiles();

            if (levelFiles.empty()) {
                levelSelectRoot->AddNew<LE::GOText>(480, 400, "Aucun niveau présent.", 32)->SetColor(WHITE);
            }
            else {
                int yPos = 400;
                for (size_t i = 0; i < levelFiles.size(); i++) {
                    string levelName = levelFiles[i].substr(0, levelFiles[i].find_last_of('.'));
                    string currentLevelFile = levelFiles[i]; // Capture de la valeur

                    levelSelectRoot->AddNew<LE::GOButton>(500, yPos, 200, 50, levelName,
                        [engine, currentLevelFile]() {
                            selectedLevelFile = currentLevelFile;
                            engine->SwitchScene("GamePlayScene");
                        }, "LevelButton_" + levelName);
                    yPos += 80;
                }
            }
        }
        else if (engine->GetCurrentActiveSceneName() == "GamePlayScene" && !selectedLevelFile.empty()) {
            InitializeNewGame(engine, selectedLevelFile);
        }
        else if (engine->GetCurrentActiveSceneName() == "GameOverScene") {
            auto gameOverScene = engine->FindScene("GameOverScene");
            if (gameOverScene) {
                std::vector<std::shared_ptr<LE::GameObject>> toRemove;
                auto components = gameOverScene->GetComponents();
                for (auto& component : components) {
                    if (component->GetName() == "ResultEmojiText" || 
                        component->GetName() == "ResultMessageText" ||
                        component->GetName() == "CauseOfDeathText") {
                        toRemove.push_back(component);
                    }
                }
                for (auto& component : toRemove) {
                    gameOverScene->RemoveGameObject2D(component);
                }

                const char* emoji_text_str = LE::GOGameDirector::_LastGameWon ? ":-)" : ":-(";
                float emojiTextWidth = MeasureText(emoji_text_str, 100);
                float emojiX = (screenWidth_const / 2.0f) - (emojiTextWidth / 2.0f);
                auto emoji = gameOverScene->AddNew<LE::GOText>(emojiX, 200, emoji_text_str, 100);
                if (emoji) {
                    emoji->SetName("ResultEmojiText");
                    emoji->SetColor(WHITE);
                }

                std::string message_str = LE::GOGameDirector::_LastGameWon
                    ? TextFormat("Gagne au tour %d/%d", LE::GOGameDirector::_LastTurnCount, LE::GOGameDirector::_LastMaxTurns)
                    : TextFormat("Mort au tour %d/%d", LE::GOGameDirector::_LastTurnCount, LE::GOGameDirector::_LastMaxTurns);
                float messageTextWidth = MeasureText(message_str.c_str(), 60);
                float messageX = (screenWidth_const / 2.0f) - (messageTextWidth / 2.0f);
                auto mainText = gameOverScene->AddNew<LE::GOText>(messageX, 400, message_str.c_str(), 60);
                if (mainText) {
                    mainText->SetName("ResultMessageText");
                    mainText->SetColor(WHITE);
                }

                if (!LE::GOGameDirector::_LastGameWon && !LE::GOGameDirector::_LastCauseOfDeath.empty()) {
                    std::string causeOfDeathMsg = "Cause du deces: " + LE::GOGameDirector::_LastCauseOfDeath;
                    float causeTextWidth = MeasureText(causeOfDeathMsg.c_str(), 40);
                    float causeX = (screenWidth_const / 2.0f) - (causeTextWidth / 2.0f);
                    auto causeText = gameOverScene->AddNew<LE::GOText>(causeX, 550, causeOfDeathMsg.c_str(), 40);
                    if (causeText) {
                        causeText->SetName("CauseOfDeathText");
                        causeText->SetColor(WHITE);
                    }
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
            if (engine->GetCurrentActiveSceneName() != "GamePlayScene")
            {
                engine->SetActiveCamera(nullptr);
            }
        }
    );

    engine->SetUnloadingCallback([&]
        {
            if (engine->GetCurrentActiveSceneName() == "GamePlayScene") {
                CleanupGameScene(engine);
            }
        }
    );

    if (engine)
    {
        engine->SetClearColor(ORANGE);
        engine->StartGame("MenuScene");
    }
}