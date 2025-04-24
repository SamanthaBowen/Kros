#include "Opaques.hpp"

using namespace std;
using namespace Kros::Core;
using namespace Kros::Core::detail;

bool ObjectCaster<shared_ptr<Opaque>>::Is(const Object& obj)						{ return obj.Is<OpaqueAccess>(); }
Object ObjectCaster<shared_ptr<Opaque>>::ToObject(const shared_ptr<Opaque>& val)	{ return OpaqueAccess(val); }
shared_ptr<Opaque> ObjectCaster<shared_ptr<Opaque>>::FromObject(const Object& obj)	{ return object_cast<OpaqueAccess>(obj).GetOpaque(); }

bool ObjectCaster<Opaque*>::Is(const Object& obj)									{ return obj.Is<OpaqueAccess>(); }
Object ObjectCaster<Opaque*>::ToObject(Opaque* val)									{ return OpaqueAccess(val).GetOpaque(); }
