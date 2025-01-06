#include "FiatConceptClass.hpp"

#include "Standard/Standard.hpp"

using namespace std;
using namespace Kros::Core;
using namespace Kros::Core::detail;

FiatDataClass FiatConceptClass::GetSymbolicType()
{
	return Standard::FiatConceptClass::value();
}

FiatConceptClass::FiatConceptClass(Symbol name, ConceptClassInfo info) :
	mName(move(name)),
	mInfo(move(info))
{
}

string FiatConceptClass::to_string() const
{
	ostringstream str;

	// TODO: Include Info?
	str << "fiatconceptclass \"" << mName << "\"";
	return str.str();
}

Symbol FiatConceptClass::GetName() const
{
	return mName;
}

const ConceptClassInfo& FiatConceptClass::GetInfo() const
{
	return mInfo;
}
