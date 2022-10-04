#include "Serializer.hpp"

#include "Kros/Core/Symbolic/FiatDataClass.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;

FiatDataClass Serializer<FiatDataClass>::Read(array_view<uint8_t>& data, const ObjectDataExtra* extra)
{
	auto name = Serializer<Symbol>::Read(data, extra);
	auto fields = Serializer<unordered_set<Symbol>>::Read(data, extra);

	return FiatDataClass { move(name), move(fields) };
}

void Serializer<FiatDataClass>::Write(vector<uint8_t>& data, ObjectDataExtra* extra, const FiatDataClass& obj)
{
	Serializer<Symbol>::Write(data, extra, obj.GetName());
	Serializer<unordered_set<Symbol>>::Write(data, extra, obj.GetCanonicalFields());
}
