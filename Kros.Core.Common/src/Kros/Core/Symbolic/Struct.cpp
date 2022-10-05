#include "Struct.hpp"

#include "detail/Serializers/Structures.hpp"
#include "detail/Serializers/Reflection.hpp"
#include "detail/Serializers/Collections.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;

Struct Serializer<Struct>::Read(array_view<uint8_t>& data, const ObjectDataExtra* extra)
{
	return Struct { Serializer<map<Symbol, Object>>::Read(data, extra) };
}

void Serializer<Struct>::Write(vector<uint8_t>& data, ObjectDataExtra* extra, const Struct& obj)
{
	Serializer<map<Symbol, Object>>::Write(data, extra, obj.GetMemberOverrides());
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
