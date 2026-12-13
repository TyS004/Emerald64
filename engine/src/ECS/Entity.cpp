#include "ECS/Entity.h"
#include "ECS/ComponentManager.h"

using namespace E64;
using namespace ECS;

static uint32_t id = 0;

Entity E64::ECS::EntityManager::createEntity(){
    ComponentMask mask = 0;
    Entity e = id++;

    EntityIndex::entity_index[e] = mask;
    return e;
}

void E64::ECS::EntityManager::registerEntity(ECS::Entity e){
    ComponentMask mask = 0;

    EntityIndex::entity_index[e] = mask;
}

void E64::ECS::EntityManager::deleteEntity(ECS::Entity e){
    EntityIndex::entity_index.erase(e);
    ECS::ComponentManager::flushEntity(e);
}

void E64::ECS::EntityManager::flushEntites(){
    EntityIndex::entity_index.clear();
    id = 0;
}