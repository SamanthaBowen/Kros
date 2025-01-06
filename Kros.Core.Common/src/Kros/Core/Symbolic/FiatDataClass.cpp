#include "FiatDataClass.hpp"

#include "Kros/Core/Symbolic/Object.hpp"
#include "Standard/Standard.hpp"

using namespace std;
using namespace Kros::Core;
using namespace Kros::Core::detail;

FiatDataClass FiatDataClass::GetSymbolicType()
{
	return Standard::FiatDataClass::value();
}

FiatDataClass::FiatDataClass(Symbol name, DataClassInfo info) :
	mName(move(name)),
	mInfo(move(info))
{
}

FiatDataClass::operator DataClass() const
{
	return DataClass(Object(*this));
}

string FiatDataClass::to_string() const
{
	ostringstream str;

	str << "fiatdataclass \"" << mName << "\" { CanonicalFields={";

	bool isFirst = true;
	for (const auto& canonicalField : mInfo.CanonicalFields)
	{
		if (exchange(isFirst, false))
			str << " ";
		else
			str << ", ";

		str << canonicalField;
	}

	str << " } }";
	return str.str();
}

Symbol FiatDataClass::GetName() const
{
	return mName;
}

const DataClassInfo& FiatDataClass::GetInfo() const
{
	return mInfo;
}
