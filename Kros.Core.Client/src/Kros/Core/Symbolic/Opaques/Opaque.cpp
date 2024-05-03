#include "Opaque.hpp"

#include "Kros/Core/Symbolic/Opaques/detail/OpaqueManager.hpp"
#include "Kros/Core/Symbolic/detail/Serializers/Opaques.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;

Opaque::Opaque(OpaqueAccess access) :
	__Kros_Access(move(access))
{
}

Opaque::~Opaque()
{
}
