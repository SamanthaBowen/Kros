#include "OpaqueProc.hpp"

#include "Kros/Core/Symbolic/detail/Serializers/Object.hpp"
#include "Kros/Core/Symbolic/detail/Serializers/Opaques.hpp"
#include "Kros/Core/Symbolic/Standard/Standard.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;
using namespace Kros::Core::Expressions;

OpaqueConstructor Serializer<OpaqueConstructor>::Read(array_view<uint8_t>& data, const ObjectDataMeta* meta)
{
	auto function = Serializer<OpaqueConstructorFunc>::Read(data, meta);
	auto argument = Serializer<Object>::Read(data, meta);

	return OpaqueConstructor { move(function), move(argument) };
}

void Serializer<OpaqueConstructor>::Write(vector<uint8_t>& data, ObjectDataMeta* meta, const OpaqueConstructor& obj)
{
	Serializer<OpaqueConstructorFunc>::Write(data, meta, obj.Function);
	Serializer<Object>::Write(data, meta, obj.Argument);
}

FiatDataClass OpaqueConstructor::symbolic_type()
{
	return Standard::OpaqueConstructor::value();
}

string OpaqueConstructor::to_string() const
{
	return Function.to_string() + "(" + Argument.to_literal_string() + ")";
}
