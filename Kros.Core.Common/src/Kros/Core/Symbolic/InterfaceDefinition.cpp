#include "InterfaceDefinition.hpp"

#include "detail/Serializers/Collections.hpp"
#include "detail/Serializers/Functions.hpp"
#include "detail/Serializers/Reflection.hpp"
#include "detail/Serializers/Misc.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;

InterfaceDefinition Serializer<InterfaceDefinition>::Read(array_view<uint8_t>& data, const ObjectDataExtra* extra)
{
	auto interface = Serializer<Interface>::Read(data, extra);

	// Written as Set, but should be readable as List.
	auto symbolDefinitions = Serializer<vector<SymbolDefinition>>::Read(data, extra);

	InterfaceDefinition obj(move(interface));

	for (auto symbolDefinition : symbolDefinitions)
		obj.AddSymbolDefinition(move(symbolDefinition));

	return obj;
}

void Serializer<InterfaceDefinition>::Write(vector<uint8_t>& data, ObjectDataExtra* extra, const InterfaceDefinition& obj)
{
	Serializer<Interface>::Write(data, extra, obj.GetInterface());

	unordered_set<SymbolDefinition> symbolDefinitions;

	for (const auto& symbolDefinitionBySymbol : obj.GetSymbolDefinitionsBySymbol())
		symbolDefinitions.insert(symbolDefinitionBySymbol.second);

	Serializer<unordered_set<SymbolDefinition>>::Write(data, extra, symbolDefinitions);
}

SymbolDefinition Serializer<SymbolDefinition>::Read(array_view<uint8_t>& data, const ObjectDataExtra* extra)
{
	SymbolDefinition obj { Serializer<Symbol>::Read(data, extra) };

	obj.FieldDefinition = Serializer<optional<Lambda>>::Read(data, extra);

	return obj;
}

void Serializer<SymbolDefinition>::Write(vector<uint8_t>& data, ObjectDataExtra* extra, const SymbolDefinition& obj)
{
	Serializer<Symbol>::Write(data, extra, obj.Symbol);
	Serializer<optional<Lambda>>::Write(data, extra, obj.FieldDefinition);
}

const Interface& InterfaceDefinition::GetInterface() const
{
	return mInterface;
}

namespace
{
	SymbolDefinition MakeEmptyDefinition(const Symbol& symbol)
	{
		return SymbolDefinition { symbol, nullopt };
	}
	
	bool IsEmpty(const SymbolDefinition& symbolDefinition)
	{
		return
			(symbolDefinition.FieldDefinition == nullopt);
	}
}

SymbolDefinition InterfaceDefinition::GetSymbolDefinition(const Symbol& symbol) const
{
	const auto iter = mSymbolDefinitions.find(symbol);
	if (iter != mSymbolDefinitions.end())
		return iter->second;
	else
		return MakeEmptyDefinition(symbol);
}

void InterfaceDefinition::AddSymbolDefinition(SymbolDefinition symbolDefinition)
{
	if (IsEmpty(symbolDefinition))
		mSymbolDefinitions.erase(move(symbolDefinition.Symbol));
	else
	{
		auto symbol = symbolDefinition.Symbol;
		mSymbolDefinitions.emplace(move(symbol), move(symbolDefinition));
	}
}
