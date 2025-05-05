#include <iostream>
#include <memory>

#include "raylib.h"
#include "raymath.h"

#include "LoopEngine/Global.h"
#include "LoopEngine/GameObject/GOComposite.h"
#include "LoopEngine/GameObject/GO3DModel.h"

using namespace std;
int main()
{
    shared_ptr<LE::Engine> engine = InitLoopEngine3D(1000, 1000, "Exercice animation", 60, "TestScene");
    auto root = engine->FindScene("TestScene");

    //Demo ressources par default.
    const string modelBridgePath = "3D/bridge.obj"s;
    const string texelCheckerPath = "resources/texel_checker.png"s;
    const string diffuseBridgePath = "3D/bridge_diffuse.png"s;
    auto bridge = root->AddNew<LE::GO3DModel>("INCORRECTE", "INCORRECTE");
    bridge->SetPosition3D({ 0.f,0.f,0.f });
    bridge->SetScale({ 0.5f,0.5f,0.5f });

    engine->SetLoadingCallback([&]
        {

        }
    );

    engine->SetDraw3DCallback(
        [&]
        {
        }
    );

    engine->SetLateUpdateCallback(
        [&]
        {
        }
    );

    engine->SetUnloadingCallback([&]
        {
        }
    );

    if (engine)
    {
        engine->SetClearColor(ORANGE);
        engine->StartGame("TestScene");
    }
}