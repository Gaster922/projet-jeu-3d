#pragma once

#include <string>
#include <map>
#include <functional>
#include <optional>
#include "raylib.h"
#include "LoopEngine/ServiceLocator.h"
#include "LoopEngine/BaseObject.h"
#include "LoopEngine/Logger.h"
using namespace std;

namespace LE
{
    class IRessourceManager : public IService, public IBaseObject
    {
        public:
             virtual Texture LoadTexture(std::string& InPath, bool InShouldLoadNewInstance) = 0;
             virtual Model LoadModel(std::string& InPath, bool InShouldLoadNewInstance) = 0;
             virtual Image LoadImage(std::string& InPath, bool InShouldLoadNewInstance) = 0;
             virtual void UnloadAll() = 0;
    };

    template<typename T>
    class RessourceManagerForType
    {
        public:
            RessourceManagerForType(const std::string& InCommonFolder, const std::string& InLocalFolder, const std::string& InDefaultRessourcePath, std::function<T(const char* fileName)> InLoadingFunction, std::function<void(T)> InUnloadingFunction)
                :_CommonFolder(InCommonFolder)
                ,_LocalFolder(InLocalFolder)
                ,_DefaultRessourcePath(InDefaultRessourcePath)
                ,_LoadingFunction(InLoadingFunction)
                ,_UnloadingFunction(InUnloadingFunction)
            {}

            virtual ~RessourceManagerForType()
            {}

            T Load(std::string& InPath, bool InShouldLoadNewInstance = false)
            {
                std::string localSearch = _LocalFolder + InPath;
                std::string commonSearch = _CommonFolder + InPath;
                if (LoadInternal(InPath, InShouldLoadNewInstance).has_value())
                {
                    return _mapLoadedObjects[InPath];
                }
                else if (LoadInternal(localSearch, InShouldLoadNewInstance).has_value())
                {
                    return _mapLoadedObjects[localSearch];
                }
                else if (LoadInternal(commonSearch, InShouldLoadNewInstance).has_value())
                {
                    return _mapLoadedObjects[commonSearch];
                }

                string errorMsg = "Could not find ressource in the following paths: "s + "\n" + InPath + "\n" + localSearch + "\n" + commonSearch;
                LOG(errorMsg, LE::TLevel::eERROR);
                LOG("Returning default ressource...", LE::TLevel::eERROR);
                std::string commonDefaultSearch = _CommonFolder + _DefaultRessourcePath;
                if (LoadInternal(commonDefaultSearch, InShouldLoadNewInstance).has_value())
                {
                    return _mapLoadedObjects[commonDefaultSearch];
                }
                T ret{};
                return ret;
            }

            void UnloadAll()
            {
                for (auto& pair : _mapLoadedObjects)
                {
                    _UnloadingFunction(pair.second);
                }
                _mapLoadedObjects.clear();
            }

        private:
            std::optional<T> LoadInternal(const std::string& InPathToLoad, bool InShouldLoadNewInstance)
            {
                const char* cPathToLoad = InPathToLoad.c_str();
                if (InShouldLoadNewInstance)
                {
                    if (FileExists(cPathToLoad))
                    {
                        return _LoadingFunction(cPathToLoad);
                    }
                    else
                    {
                        return {};
                    }
                }else if (_mapLoadedObjects.find(InPathToLoad) == _mapLoadedObjects.end())
                {
                    if (FileExists(cPathToLoad))
                    {
                        _mapLoadedObjects[InPathToLoad] = _LoadingFunction(cPathToLoad);
                        return _mapLoadedObjects[InPathToLoad];
                    }
                    return {};
                }
                return _mapLoadedObjects[InPathToLoad];
            }

            std::map<std::string, T> _mapLoadedObjects;
            const std::string _CommonFolder;
            const std::string _LocalFolder;
            std::function<T(const char*)> _LoadingFunction = nullptr;
            std::function<void(T)> _UnloadingFunction = nullptr;
            const std::string _DefaultRessourcePath;
    };


    class RessourceManager : public ServiceBase<IRessourceManager>
    {
    public:
        RessourceManager(const std::string& InCommonFolder, const std::string& InLocalFolder);
        virtual ~RessourceManager() {}

        //IService interface
        virtual Texture LoadTexture(std::string& InPath, bool InShouldLoadNewInstance = false) override;
        virtual Model LoadModel(std::string& InPath, bool InShouldLoadNewInstance = false) override;
        virtual Image LoadImage(std::string& InPath, bool InShouldLoadNewInstance = false) override;
        virtual void UnloadAll() override;

    protected:
        RessourceManagerForType<Texture> _textureLoader;
        RessourceManagerForType<Model> _modelLoader;
        RessourceManagerForType<Image> _imageLoader;
    };
};

