#include <numeric>

#include "LoopEngine/Logger.h"
#include "LoopEngine/Global.h"
#include "LoopEngine/GameObject/GO3DModel.h"
#include "GO3DBase.h"

LE::GO3DBase::GO3DBase(const string& InName)
	:GOComposite(InName)
{
}

LE::GO3DBase::~GO3DBase()
{
}

void LE::GO3DBase::SetPosition3D(const Vector3& InPosition)
{
	SetPosition({ InPosition.x, InPosition.y });
	_z = InPosition.z;
}

Vector3 LE::GO3DBase::GetPosition3D() const
{
	return LE::FormV3(GetPosition(), _z);
}

Vector3 LE::GO3DBase::GetWorldPosition3D() const
{
	return LE::FormV3(GetWorldPosition(), _z);
}

void LE::GO3DBase::SetRotationAxis(const Vector3& InRotationAxis)
{
	_RotationAxis = InRotationAxis;
}

Vector3 LE::GO3DBase::GetRotationAxis() const
{
	return _RotationAxis;
}

void LE::GO3DBase::SetRotationAngle(float InRotationInDegree)
{
	_Rotation = InRotationInDegree;
}

float LE::GO3DBase::GetRotationAngle() const
{
	return _Rotation;
}

void LE::GO3DBase::SetScale(const Vector3& InScale)
{
	_Scale = InScale;
}

Vector3 LE::GO3DBase::GetScale() const
{
	return _Scale;
}
