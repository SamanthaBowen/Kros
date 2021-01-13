#include "SymbolicStruct.hpp"

#include <Unicorn/Utils/Hash/hash.hpp>

using namespace std;

using namespace Unicorn::Utils;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Core::Symbolic;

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
