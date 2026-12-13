#ifndef ENTITY_H
#define ENTITY_H

#include <unordered_map>

#include "ECS/Component.h"
#include "E64Core.h"

namespace E64 {
	namespace ECS {
		using Entity = uint32_t;

		struct E64_API EntityIndex {
			static std::unordered_map<ECS::Entity, ECS::ComponentMask> entity_index;
		};
	}
}

#endif