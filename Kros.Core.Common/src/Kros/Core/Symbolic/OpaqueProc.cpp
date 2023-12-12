#include "OpaqueProc.hpp"

#include "detail/Serializers/Object.hpp"
#include "detail/Serializers/Opaques.hpp"
#include "detail/Serializers/Functions.hpp"

#include "Standard/Standard.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;
using namespace Kros::Core::Expressions;

FiatDataClass OpaqueProc::symbolic_type()
{
	return Standard::OpaqueProc::value();
}

OpaqueProc Serializer<OpaqueProc>::Read(array_view<uint8_t>& data, const ObjectDataMeta* meta)
{
	auto function = Serializer<OpaqueProcFunc>::Read(data, meta);
	auto argument = Serializer<Object>::Read(data, meta);

	return OpaqueProc { function, argument };
}

void Serializer<OpaqueProc>::Write(vector<uint8_t>& data, ObjectDataMeta* meta, const OpaqueProc& obj)
{
	Serializer<OpaqueProcFunc>::Write(data, meta, obj.Function);
	Serializer<Object>::Write(data, meta, obj.Argument);
}

string OpaqueProc::to_string() const
{
	// TODO: Function.to_string()
	return "opaqueprocfunc.instance(...)"s + "(" + Argument.to_literal_string() + ")";
}
