#include "Opaques.hpp"

#include "Kros/Core/Symbolic/detail/ObjectDataExtra.hpp"
#include "Kros/Core/Symbolic/detail/OpaqueManager.hpp"
#include "Kros/Core/Symbolic/detail/Serializers/Integers.hpp"
#include "Kros/Core/Symbolic/detail/Serializers/Opaque.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;

shared_ptr<OpaqueStub> Serializer<shared_ptr<OpaqueStub>>::Read(array_view<uint8_t>& data, const ObjectDataExtra* extra)
{
	const auto id = Serializer<OpaqueId>::Read(data, extra);

	if (extra)
	{
		for (const auto& opaqueStub : extra->OpaqueStubs)
		{
			if (opaqueStub->GetId() == id)
				return opaqueStub;
		}
	}

	return OpaqueManager::UseStub(id);
}
