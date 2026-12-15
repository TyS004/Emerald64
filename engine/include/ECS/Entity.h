#ifndef ENTITYMANAGER_H
#define ENTITYMANAGER_H

#include <unordered_map>

#include "ECS/Component.h"
#include "ECS/EntityIndex.h"
#include "E64Core.h"

namespace E64{
    namespace ECS{
        class E64_API EntityManager{
            public:
                static Entity createEntity();
                static void registerEntity(ECS::Entity e);
                static void deleteEntity(ECS::Entity e);
                static void flushEntites();
        };
    }
}

#endif