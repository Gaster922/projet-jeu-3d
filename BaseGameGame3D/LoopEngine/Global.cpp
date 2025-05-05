#include "raylib.h"
#include "raymath.h"
#include "LoopEngine/Global.h"
#include "GameObject/GOComposite.h"
#include "GameObject/GOCamera3D.h"
#include "GameObject/GO3Drenderer.h"


std::shared_ptr<LE::Engine> InitLoopEngine(int InResolutionX, int InResolutionY, const string& InTitle, int InTargetFPS)
{
    std::shared_ptr<LE::Logger> logger = std::make_shared<LE::Logger>();
    service_locator.registerService(logger);
    logger->SetAbortLevel(LE::TLevel::eNONE);
    std::string currentWorkingDirectory(GetWorkingDirectory());
    std::shared_ptr<LE::RessourceManager> ressourceManager = std::make_shared<LE::RessourceManager>(currentWorkingDirectory + "\\..\\common\\", currentWorkingDirectory + "\\res\\");
    service_locator.registerService(ressourceManager);
    std::shared_ptr<LE::Engine> engine = std::make_shared<LE::Engine>(InResolutionX, InResolutionY, InTitle, InTargetFPS);
    service_locator.registerService(engine);
    return engine;
}

std::shared_ptr<LE::Engine> InitLoopEngine3D(int InResolutionX, int InResolutionY, const string& InTitle, int InTargetFPS, const std::string& InTestSceneName)
{
    std::shared_ptr<LE::Engine> engine = InitLoopEngine(InResolutionX, InResolutionY, InTitle, InTargetFPS);
    if (!InTestSceneName.empty())
    {
        shared_ptr<LE::GOComposite> root = make_shared<LE::GOComposite>(InTestSceneName);
        engine->SetActiveCamera(root->AddNew<LE::GOCamera3D>());
        root->AddNew<LE::GO3DRenderer>("Coordinate", [](LE::GO3DRenderer& self) {
            DrawGrid(10, 1.f);
            DrawCoordinateSystem(LE::Zero3,10.f);
            });
        engine->RegisterScene(root);
    }
    return engine;
}

LE::IEngineService& GetIEngine()
{
    return GetService<LE::IEngineService>();
}

LE::ILoggerService& GetILogger()
{
    return GetService<LE::ILoggerService>();
}

LE::IRessourceManager& GetIRessourceManager()
{
    return GetService<LE::IRessourceManager>();
}

Texture LE::LoadTexture(std::string InPathTexture, bool InShouldLoadNewInstance)
{
    return GetIRessourceManager().LoadTexture(InPathTexture, InShouldLoadNewInstance);
}

Model LE::LoadModel(std::string InPathModel, bool InShouldLoadNewInstance)
{
    return GetIRessourceManager().LoadModel(InPathModel, InShouldLoadNewInstance);
}

Image LE::LoadImage(std::string InPath, bool InShouldLoadNewInstance)
{
    return GetIRessourceManager().LoadImage(InPath, InShouldLoadNewInstance);
}

Vector3 LE::FormV3(const Vector2 InV2, float InZ)
{
    return { InV2.x, InV2.y,InZ };
}

void SendLateCommand(const std::function<void(LE::Engine&)>& InNewCommand)
{
    GetIEngine().SendLateUpdateCommand(InNewCommand);
}

float RadianToDegree(float InAngleRadian)
{
    return RAD2DEG * InAngleRadian;
}

float DegreeToRadian(float InAngleDegree)
{
    return DEG2RAD * InAngleDegree;
}

float GetRandomFloat(float InMin, float InMax)
{
    return (InMax - InMin) * ((float)GetRandomValue(0, RAND_MAX) / RAND_MAX) + InMin;
}

float GetRandomFloat(Vector2 InMinMax)
{
    return GetRandomFloat(InMinMax.x, InMinMax.y);
}

Vector2 GetRandomVector(const Rectangle& InRectangle)
{
    return { InRectangle.x + GetRandomFloat(0.f,InRectangle.width),InRectangle.y + GetRandomFloat(0.f,InRectangle.height) };
}

void DrawCoordinateSystem(const Vector3& InOrigin = { 0.f,0.f,0.f }, float InScale = 1.0f)
{
    DrawCoordinateSystem(InOrigin, { InScale ,InScale ,InScale });
}

void DrawCoordinateSystem(const Vector3& InOrigin, const Vector3& InScale)
{
    constexpr float arrowLength = 0.1f;
    constexpr float arrowWidth = 0.02f;

    const Vector3 endX = Vector3Add(InOrigin, Vector3{ InScale.x,0.f,0.f });
    const Vector3 endY = Vector3Add(InOrigin, Vector3{ 0.f,InScale.y,0.f });
    const Vector3 endZ = Vector3Add(InOrigin, Vector3{ 0.f,0.f,InScale.z });

    const float arrowScaledLength = arrowLength * InScale.x;
    const float arrowScaledWidth = arrowWidth * InScale.x;
    const Vector3 endArrowX = Vector3Add(endX, Vector3{ arrowScaledLength,0.f,0.f });
    const Vector3 endArrowY = Vector3Add(endY, Vector3{ 0.f,arrowScaledLength,0.f });
    const Vector3 endArrowZ = Vector3Add(endZ, Vector3{ 0.f,0.f,arrowScaledLength });

    DrawLine3D(InOrigin, endX, RED);
    DrawLine3D(InOrigin, endY, GREEN);
    DrawLine3D(InOrigin, endZ, BLUE);
    DrawCylinderEx(endX, endArrowX, arrowScaledWidth, 0.f, 6, RED);
    DrawCylinderEx(endY, endArrowY, arrowScaledWidth, 0.f, 6, GREEN);
    DrawCylinderEx(endZ, endArrowZ, arrowScaledWidth, 0.f, 6, BLUE);
    DrawCylinderWiresEx(endX, endArrowX, arrowScaledWidth, 0.f, 6, BLACK);
    DrawCylinderWiresEx(endY, endArrowY, arrowScaledWidth, 0.f, 6, BLACK);
    DrawCylinderWiresEx(endZ, endArrowZ, arrowScaledWidth, 0.f, 6, BLACK);
}
