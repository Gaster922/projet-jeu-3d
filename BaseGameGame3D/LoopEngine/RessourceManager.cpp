#include <iostream>
#include "raylib.h"
#include "LoopEngine/RessourceManager.h"
#include "LoopEngine/Logger.h"

LE::RessourceManager::RessourceManager(const std::string& InCommonFolder, const std::string& InLocalFolder)
:_textureLoader(InCommonFolder, InLocalFolder,"resources\\texel_checker.png"s, & ::LoadTexture, &::UnloadTexture)
,_modelLoader(InCommonFolder, InLocalFolder, "3D\\20261_Pentagrammic_prism_v1.obj"s, &::LoadModel, &::UnloadModel)
,_imageLoader(InCommonFolder, InLocalFolder, "resources\\texel_checker.png"s, &::LoadImage, &::UnloadImage)
{
}

Texture LE::RessourceManager::LoadTexture(std::string& InPath, bool InShouldLoadNewInstance)
{
    return _textureLoader.Load(InPath);
}

Model LE::RessourceManager::LoadModel(std::string& InPath, bool InShouldLoadNewInstance)
{
    return _modelLoader.Load(InPath);
}

Image LE::RessourceManager::LoadImage(std::string& InPath, bool InShouldLoadNewInstance)
{
    return _imageLoader.Load(InPath);
}

void LE::RessourceManager::UnloadAll()
{
    _textureLoader.UnloadAll();
    _modelLoader.UnloadAll();
}
