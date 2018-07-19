#ifndef Unicorn_Aux_X11_Resources_detail_ResourceManager_hpp
#define Unicorn_Aux_X11_Resources_detail_ResourceManager_hpp

#include "Unicorn/Aux/X11/detail/ObjectManager.hpp"

#include "../Resource.hpp"

namespace Unicorn
{
namespace Aux
{
namespace X11
{
namespace detail
{
	class ResourceManager :
		ObjectManager<Resource>
	{
		public:
			Resource *GetResource(uint32_t id);
			void AddResource(Resource *resource);
	};

	inline Resource *ResourceManager::GetResource(uint32_t id)
	{
		return GetObject(id);
	}

	inline void ResourceManager::AddResource(Resource *resource)
	{
		AddObject(resource);
	}
}
}
}
}

#endif
