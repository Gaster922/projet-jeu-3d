#include <numeric>

#include "LoopEngine/Logger.h"
#include "LoopEngine/Global.h"
#include "LoopEngine/GameObject/GO3Drenderer.h"

LE::GO3DRenderer::GO3DRenderer(const string& InObjectName, std::function<void(GO3DRenderer& self)> InRenderingFunction)
	:GOComposite(InObjectName)
	,_RenderingCallback(InRenderingFunction)
{
}

LE::GO3DRenderer::~GO3DRenderer()
{
}

void LE::GO3DRenderer::Draw3D()
{
	GOComposite::Draw3D();
	if (_RenderingCallback != nullptr)
	{
		_RenderingCallback(*this);
	}
}