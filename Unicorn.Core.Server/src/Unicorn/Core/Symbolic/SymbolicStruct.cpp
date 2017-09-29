#include "SymbolicStruct.hpp"

#include <Unicorn/Utils/hash.hpp>

#include "Unicorn/Core/Context.hpp"

using namespace std;

using namespace Unicorn::Utils;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Core::Symbolic;

SymbolicStruct::SymbolicStruct(boost::container::map<SymbolRef, SymbolicObject> &&members) :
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
