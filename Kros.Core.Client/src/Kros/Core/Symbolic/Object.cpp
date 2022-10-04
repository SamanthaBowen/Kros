#include "Object.hpp"

#include "detail/OpaqueStub.hpp"
#include "Kros/Core/Symbolic/detail/SymbolicTraits.hpp"

using namespace std;
using namespace Kros::Core;
using namespace Kros::Core::detail;

// Opaques
Object::operator shared_ptr<OpaqueStub>() const	{ return SymbolicTraits<shared_ptr<OpaqueStub>>::FromData(mData); }
