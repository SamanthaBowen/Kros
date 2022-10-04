#include "Opaque.hpp"

#include "Kros/Core/Symbolic/detail/OpaqueManager.hpp"
#include "Kros/Core/Symbolic/detail/Serializers/Opaques.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;

void Serializer<shared_ptr<Opaque>>::Write(vector<uint8_t>& data, ObjectDataExtra* extra, shared_ptr<Opaque> obj)
{
	Serializer<shared_ptr<OpaqueStub>>::Write(data, extra, OpaqueManager::UseStub(obj.get()));
}

Opaque::Opaque(shared_ptr<OpaqueStub> stub) :
	__Kros_Stub(move(stub))
{
}

Opaque::~Opaque()
{
}
