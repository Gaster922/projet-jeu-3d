#include "LoopEngine/Logger.h"
#include "LoopEngine/GameObject/GoButton.h"
#include "GOCamera3D.h"
#include "raymath.h"


LE::GOCamera3D::GOCamera3D()
	:GOComposite("Main camera")
{
	_Camera.position = { 5.0f, 20.0f, -20.0f };
	_Camera.target = { 0.0f, 0.0f, 0.0f };
	_Camera.up = { 0.0f, 1.0f, 0.0f };
	_Camera.fovy = 45.0f;
	_Camera.projection = CAMERA_CUSTOM;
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
	if (!_PlayerLinked && _Map) {
		shared_ptr<GOPlayer> player = _Map->GetPlayer();
		if (player != nullptr) {
			_TargetPlayer = player;
			_PlayerLinked = true;
		}
	}

	if (_TargetPlayer) {
		Vector3 playerPosition = _TargetPlayer->GetPosition3D();

		_Camera.position = Vector3Add(playerPosition, _Offset);
		_Camera.target = playerPosition;
		_Camera.up = { 0.0f, 1.0f, 0.0f };
	}
	UpdateCamera(&_Camera, CAMERA_CUSTOM);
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
