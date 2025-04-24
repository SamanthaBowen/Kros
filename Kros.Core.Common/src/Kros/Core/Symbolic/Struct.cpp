#include "Struct.hpp"

#include "detail/Serializers/Structures.hpp"
#include "detail/Serializers/Reflection.hpp"
#include "detail/Serializers/Collections.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;

void Serializer<Struct>::Skip(array_view<uint8_t>& data, const ObjectDataMeta* meta, ObjectDataMeta* outMeta)
{
	return Serializer<map<Symbol, Object>>::Skip(data, meta, outMeta);
}

Struct Serializer<Struct>::Read(array_view<uint8_t>& data, const ObjectDataMeta* meta)
{
	return Struct { Serializer<map<Symbol, Object>>::Read(data, meta) };
}

void Serializer<Struct>::Write(vector<uint8_t>& data, ObjectDataMeta* meta, const Struct& obj)
{
	Serializer<map<Symbol, Object>>::Write(data, meta, obj.GetMemberOverrides());
}

string Struct::to_string() const
{
	ostringstream str;

	str << "{ ";

	bool first = true;

	for (const auto& memberOverride : mMemberOverrides)
	{
		if (first)
			first = false;
		else
			str << ", ";

		str << memberOverride.first << " = " << memberOverride.second.to_literal_string();
	}

	str << " }";
	return str.str();
}
