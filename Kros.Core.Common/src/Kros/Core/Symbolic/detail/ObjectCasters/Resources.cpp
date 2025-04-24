#include "Resources.hpp"

#include "Kros/Utils/Resources/uri.hpp"
#include "Kros/Core/Symbolic/Object.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;

bool ObjectCaster<filesystem::path>::Is(const Object& obj)
{
	return object_cast<uri>(obj).scheme() == "file";
}

filesystem::path ObjectCaster<filesystem::path>::FromObject(const Object& obj)
{
	return filesystem::path(object_cast<uri>(obj));
}

Object ObjectCaster<filesystem::path>::ToObject(const filesystem::path& val)
{
	return uri(val);
}
