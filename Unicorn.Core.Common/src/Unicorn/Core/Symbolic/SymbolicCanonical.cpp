#include "SymbolicCanonical.hpp"

#include <Unicorn/Utils/Hash/hash.hpp>

using namespace std;
using namespace Unicorn::Utils;

using namespace Unicorn::Core::Symbolic;

SymbolicCanonical::SymbolicCanonical(SymbolicNamespace class_, const SymbolicObject &argument) :
	Class(class_),
	Argument(make_unique<SymbolicObject>(argument))
{
}

SymbolicCanonical &SymbolicCanonical::operator =(const SymbolicCanonical &rhs)
{
	Class = rhs.Class;
	Argument = make_unique<SymbolicObject>(*rhs.Argument);
	return *this;
}

SymbolicCanonical &SymbolicCanonical::operator =(SymbolicCanonical &&rhs)
{
	Class = std::move(rhs.Class);
	Argument = std::move(rhs.Argument);
	return *this;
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
