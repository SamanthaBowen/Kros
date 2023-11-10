#include "Serializer.hpp"

#include "Kros/Core/Symbolic/FiatDataClass.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;

FiatDataClass Serializer<FiatDataClass>::Read(array_view<uint8_t>& data, const ObjectDataMeta* meta)
{
	auto name = Serializer<Symbol>::Read(data, meta);
	auto fields = Serializer<unordered_set<Symbol>>::Read(data, meta);

	return FiatDataClass { move(name), move(fields) };
}

void Serializer<FiatDataClass>::Write(vector<uint8_t>& data, ObjectDataMeta* meta, const FiatDataClass& obj)
{
	Serializer<Symbol>::Write(data, meta, obj.GetName());
	Serializer<unordered_set<Symbol>>::Write(data, meta, obj.GetCanonicalFields());
}
