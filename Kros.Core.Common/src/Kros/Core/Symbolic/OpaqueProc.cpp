#include "OpaqueProc.hpp"

#include "detail/Serializers/Object.hpp"
#include "detail/Serializers/Opaque.hpp"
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

OpaqueProc Serializer<OpaqueProc>::Read(array_view<uint8_t>& data, const ObjectDataExtra* extra)
{
	auto function = Serializer<OpaqueProcFunc>::Read(data, extra);
	auto argument = Serializer<Object>::Read(data, extra);

	return OpaqueProc { function, argument };
}

void Serializer<OpaqueProc>::Write(vector<uint8_t>& data, ObjectDataExtra* extra, const OpaqueProc& obj)
{
	Serializer<OpaqueProcFunc>::Write(data, extra, obj.Function);
	Serializer<Object>::Write(data, extra, obj.Argument);
}

string OpaqueProc::to_string() const
{
	// TODO: Function.to_string()
	return "opaqueprocfunc.instance(...)"s + "(" + Argument.to_literal_string() + ")";
}
