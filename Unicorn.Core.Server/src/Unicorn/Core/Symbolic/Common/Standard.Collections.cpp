#include "detail/DefinitionMacros.hpp"
#include "Standard.Collections.hpp"

using namespace std;
using namespace Unicorn::Core::Symbolic::Common;

DEFINE_MEMBER(Standard, Collections, "Collections");

DEFINE_MEMBER(Standard::Collections, Contains, "_:_");
DEFINE_MEMBER(Standard::Collections, ItemAccess, "_[_]");
DEFINE_MEMBER(Standard::Collections, AppendRight, "_:+._");
DEFINE_MEMBER(Standard::Collections, AppendLeft, "_.+:_");
DEFINE_MEMBER(Standard::Collections, Concat, "_:+:_");

DEFINE_MEMBER(Standard::Collections, Collection, "collection");
	DEFINE_MEMBER(Standard::Collections::Collection, Count, "Count");
	DEFINE_MEMBER(Standard::Collections::Collection, CountOf, "CountOf");

DEFINE_MEMBER(Standard::Collections, List, "list");
	DEFINE_MEMBER(Standard::Collections::List, Element, "Element");

DEFINE_MEMBER(Standard::Collections, Array, "array");
	DEFINE_MEMBER(Standard::Collections::Array, Element, "Element");
	DEFINE_MEMBER(Standard::Collections::Array, Length, "Length");

DEFINE_MEMBER(Standard::Collections, Set, "set");
DEFINE_MEMBER(Standard::Collections, Multiset, "multiset");

DEFINE_MEMBER(Standard::Collections, Map, "map");
	DEFINE_MEMBER(Standard::Collections::Map, Key, "Key");
	DEFINE_MEMBER(Standard::Collections::Map, Value, "Value");
	DEFINE_MEMBER(Standard::Collections::Map, Entries, "Entries");
	DEFINE_MEMBER(Standard::Collections::Map, Keys, "Keys");
	DEFINE_MEMBER(Standard::Collections::Map, Values, "Values");

DEFINE_MEMBER(Standard::Collections, Orderedset, "orderedset");
