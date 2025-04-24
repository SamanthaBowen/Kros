#include "InterfaceDefinition.hpp"

#include "detail/Serializers/Collections.hpp"
#include "detail/Serializers/Functions.hpp"
#include "detail/Serializers/Reflection.hpp"
#include "detail/Serializers/Misc.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;

void Serializer<InterfaceDefinition>::Skip(array_view<uint8_t>& data, const ObjectDataMeta* meta, ObjectDataMeta* outMeta)
{
	Serializer<Interface>::Skip(data, meta, outMeta);
	Serializer<vector<SymbolDefinition>>::Skip(data, meta, outMeta);
}

InterfaceDefinition Serializer<InterfaceDefinition>::Read(array_view<uint8_t>& data, const ObjectDataMeta* meta)
{
	auto interface = Serializer<Interface>::Read(data, meta);

	// Written as Set, but should be readable as List.
	auto symbolDefinitions = Serializer<vector<SymbolDefinition>>::Read(data, meta);

	InterfaceDefinition obj(move(interface));

	for (auto symbolDefinition : symbolDefinitions)
		obj.AddSymbolDefinition(move(symbolDefinition));

	return obj;
}

void Serializer<InterfaceDefinition>::Write(vector<uint8_t>& data, ObjectDataMeta* meta, const InterfaceDefinition& obj)
{
	Serializer<Interface>::Write(data, meta, obj.GetInterface());

	unordered_set<SymbolDefinition> symbolDefinitions;

	for (const auto& symbolDefinitionBySymbol : obj.GetSymbolDefinitionsBySymbol())
		symbolDefinitions.insert(symbolDefinitionBySymbol.second);

	Serializer<unordered_set<SymbolDefinition>>::Write(data, meta, symbolDefinitions);
}

void Serializer<SymbolDefinition>::Skip(array_view<uint8_t>& data, const ObjectDataMeta* meta, ObjectDataMeta* outMeta)
{
	Serializer<Symbol>::Skip(data, meta, outMeta);
	Serializer<optional<Lambda>>::Skip(data, meta, outMeta);
}

SymbolDefinition Serializer<SymbolDefinition>::Read(array_view<uint8_t>& data, const ObjectDataMeta* meta)
{
	SymbolDefinition obj { Serializer<Symbol>::Read(data, meta) };

	obj.FieldDefinition = Serializer<optional<Lambda>>::Read(data, meta);

	return obj;
}

void Serializer<SymbolDefinition>::Write(vector<uint8_t>& data, ObjectDataMeta* meta, const SymbolDefinition& obj)
{
	Serializer<Symbol>::Write(data, meta, obj.Symbol);
	Serializer<optional<Lambda>>::Write(data, meta, obj.FieldDefinition);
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
