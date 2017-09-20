#include "SymbolicCanonical.hpp"

#include <Unicorn/Utils/combined_hash.hpp>

using namespace std;
using namespace Unicorn::Utils;

using namespace Unicorn::Core::Symbolic;

SymbolicCanonical::SymbolicCanonical(SymbolicType class_, const SymbolicObject &argument) :
	Class(class_),
	Argument(make_unique<SymbolicObject>(argument))
{
}

bool SymbolicCanonical::operator==(const SymbolicCanonical &rhs) const
{
	return (Class == rhs.Class) && (*Argument == *rhs.Argument);
}

bool SymbolicCanonical::operator!=(const SymbolicCanonical &rhs) const
{
	return (Class != rhs.Class) || (*Argument != *rhs.Argument);
}

bool SymbolicCanonical::operator<(const SymbolicCanonical &rhs) const
{
	return (Class != rhs.Class) ? (Class < rhs.Class) : (*Argument < *rhs.Argument);
}

bool SymbolicCanonical::operator>(const SymbolicCanonical &rhs) const
{
	return (Class != rhs.Class) ? (Class > rhs.Class) : (*Argument > *rhs.Argument);
}

bool SymbolicCanonical::operator<=(const SymbolicCanonical &rhs) const
{
	return (Class != rhs.Class) ? (Class <= rhs.Class) : (*Argument <= *rhs.Argument);
}

bool SymbolicCanonical::operator>=(const SymbolicCanonical &rhs) const
{
	return (Class != rhs.Class) ? (Class >= rhs.Class) : (*Argument >= *rhs.Argument);
}

size_t SymbolicCanonical::hash_code() const
{
	return combined_hash(Class, Argument);
}
