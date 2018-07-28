#include "ResourceManager.hpp"

using namespace std;
using namespace Unicorn::Aux::X11;
using namespace Unicorn::Aux::X11::detail;

ResourceManager::ResourceManager() :
	ObjectManager(3)
{
}

Resource *ResourceManager::GetResource(uint32_t id)
{
	Resource *out;

	if (TryGetObject(id, out))
		return out;
	else
		throw invalid_argument("Invalid Resource ID");
}

void ResourceManager::AddResource(Resource *resource)
{
	AddObject(resource);
}
