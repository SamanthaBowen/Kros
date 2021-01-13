#include "SymbolicStruct.hpp"

#include <Kros/Utils/Hash/hash.hpp>

using namespace std;

using namespace Kros::Utils;
using namespace Kros::Utils::Text;

using namespace Kros::Core::Symbolic;

SymbolicStruct::SymbolicStruct()
{
}

SymbolicStruct::SymbolicStruct(boost::container::map<Symbol, SymbolicObject> &&members) :
	Members(move(members))
{
}

bool SymbolicStruct::operator==(const SymbolicStruct &rhs) const
{
	return Members == rhs.Members;
}

bool SymbolicStruct::operator!=(const SymbolicStruct &rhs) const
{
	return Members != rhs.Members;
}

bool SymbolicStruct::operator<(const SymbolicStruct &rhs) const
{
	return Members < rhs.Members;
}

bool SymbolicStruct::operator>(const SymbolicStruct &rhs) const
{
	return Members > rhs.Members;
}

bool SymbolicStruct::operator<=(const SymbolicStruct &rhs) const
{
	return Members <= rhs.Members;
}

bool SymbolicStruct::operator>=(const SymbolicStruct &rhs) const
{
	return Members >= rhs.Members;
}

size_t SymbolicStruct::hash_code() const
{
	return collection_hash(Members);
}
