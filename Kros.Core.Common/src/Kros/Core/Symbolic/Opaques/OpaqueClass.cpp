#include <Kros/Core/Symbolic/Opaques/OpaqueClass.hpp>

#include <mutex>
#include <shared_mutex>
#include <unordered_map>

#include <Kros/Utils/Casts.hpp>

#include "Kros/Core/Symbolic/Opaques/detail/OpaqueClassImpl.hpp"

#include "Kros/Core/Symbolic/detail/Serializers/Types.hpp"
#include "Kros/Core/Symbolic/detail/Serializers/Opaques.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;

OpaqueClass Serializer<OpaqueClass>::Read(array_view<uint8_t>& data, const ObjectDataMeta* meta)
{
	return OpaqueClass(Serializer<shared_ptr<OpaqueClassImpl>>::Read(data, meta));
}

void Serializer<OpaqueClass>::Write(vector<uint8_t>& data, ObjectDataMeta* meta, OpaqueClass obj)
{
	Serializer<shared_ptr<OpaqueClassImpl>>::Write(data, meta, obj.mImpl);
}

OpaqueClass::OpaqueClass(Object other) :
	OpaqueClass((std::shared_ptr<Opaque>)std::move(other))
{
}

OpaqueClass::operator Object() const
{
	return (std::shared_ptr<Opaque>)(*this);
}
