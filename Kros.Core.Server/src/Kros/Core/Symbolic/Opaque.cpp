#include "Opaque.hpp"

#include <map>
#include <unordered_map>

using namespace std;
using namespace Kros::Core;
using namespace Kros::Core::detail;

namespace
{
	unordered_map<OpaqueId, Opaque*> gOpaques;
}

Opaque* Opaque::Get(OpaqueId id)
{
	return gOpaques.at(id);
}

Opaque::Opaque(OpaqueClass class_) :
	OpaqueStubImpl(move(class_))
{
	gOpaques.emplace(GetId(), this);
}

Opaque::Opaque(uninitialized_class_t class_) :
	OpaqueStubImpl(move(class_))
{
	gOpaques.emplace(mId, this);
}

Opaque::~Opaque()
{
	gOpaques.erase(mId);
}
