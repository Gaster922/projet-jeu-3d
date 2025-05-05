#include "LoopEngine/Logger.h"
#include "LoopEngine/GameObject/GoButton.h"
#include "GOCamera3D.h"

LE::GOCamera3D::GOCamera3D()
	:GOComposite("Main camera")
{
	_Camera.position = { 5.0f, 10.0f, -10.0f };
	_Camera.target = { 0.0f, 0.0f, 0.0f };
	_Camera.up = { 0.0f, 1.0f, 0.0f };
	_Camera.fovy = 45.0f;
	_Camera.projection = CAMERA_PERSPECTIVE;
}

LE::GOCamera3D::GOCamera3D(const Camera3D& InCamera)
	:GOComposite("Main camera"), _Camera(InCamera)
{
}

Camera3D& LE::GOCamera3D::GetCameraRef()
{
	return _Camera;
}

void LE::GOCamera3D::PreUpdate()
{
	UpdateCamera(&_Camera, CAMERA_FREE);
	if (IsKeyPressed('Z'))
	{
		_Camera.target = { 0.0f, 0.0f, 0.0f };
	}
}

void LE::GOCamera3D::DrawDebug()
{
	DrawRectangle(10, 10, 320, 93, Fade(SKYBLUE, 0.5f));
	DrawRectangleLines(10, 10, 320, 93, BLUE);
	DrawText("Free camera default controls:", 20, 20, 10, BLACK);
	DrawText("- Mouse Wheel to Zoom in-out", 40, 40, 10, DARKGRAY);
	DrawText("- Mouse Wheel Pressed to Pan", 40, 60, 10, DARKGRAY);
	DrawText("- Z to zoom to (0, 0, 0)", 40, 80, 10, DARKGRAY);
}
