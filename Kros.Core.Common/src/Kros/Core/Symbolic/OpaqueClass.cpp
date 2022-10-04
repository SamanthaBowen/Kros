#include "Kros/Core/Symbolic/OpaqueClass.hpp"

#include <mutex>
#include <shared_mutex>
#include <unordered_map>

#include <Kros/Utils/Casts.hpp>

#include "Kros/Core/Symbolic/detail/OpaqueClassImpl.hpp"

#include "detail/Serializers/Types.hpp"
#include "detail/Serializers/Opaque.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;

OpaqueClass Serializer<OpaqueClass>::Read(array_view<uint8_t>& data, const ObjectDataExtra* extra)
{
	return OpaqueClass(Serializer<shared_ptr<OpaqueClassImpl>>::Read(data, extra));
}

void Serializer<OpaqueClass>::Write(vector<uint8_t>& data, ObjectDataExtra* extra, OpaqueClass obj)
{
	Serializer<shared_ptr<OpaqueClassImpl>>::Write(data, extra, obj.mImpl);
}

OpaqueClass::OpaqueClass(Object other) :
	OpaqueClass((std::shared_ptr<Opaque>)std::move(other))
{
}

OpaqueClass::operator Object() const
{
	return (std::shared_ptr<Opaque>)(*this);
}
