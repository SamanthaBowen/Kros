#include "Opaques.hpp"

#include "Kros/Core/Symbolic/detail/ObjectDataMeta.hpp"
#include "Kros/Core/Symbolic/detail/OpaqueManager.hpp"
#include "Kros/Core/Symbolic/detail/Serializers/Integers.hpp"
#include "Kros/Core/Symbolic/detail/Serializers/Opaque.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;

shared_ptr<OpaqueStub> Serializer<shared_ptr<OpaqueStub>>::Read(array_view<uint8_t>& data, const ObjectDataMeta* meta)
{
	const auto id = Serializer<OpaqueId>::Read(data, meta);

	if (meta)
	{
		for (const auto& opaqueStub : meta->OpaqueStubs)
		{
			if (opaqueStub->GetId() == id)
				return opaqueStub;
		}
	}

	return OpaqueManager::UseStub(id);
}
