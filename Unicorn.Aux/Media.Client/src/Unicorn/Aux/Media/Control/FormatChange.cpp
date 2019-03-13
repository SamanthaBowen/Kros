#include "FormatChange.hpp"

#include "Unicorn/Aux/Media/InitialStreamFormat.hpp"

using namespace std;
using namespace Unicorn::Utils;
using namespace Unicorn::Aux::Media;
using namespace Unicorn::Aux::Media::Control;

FormatChange::FormatChange() :
	mStreamFormat(InitialStreamFormat())
{
}

FormatChange::FormatChange(const FormatChange &other) :
	mStreamFormat(other.mStreamFormat)
{
}

FormatChange::FormatChange(FormatChange &&other) :
	mStreamFormat(move(other.mStreamFormat))
{
}

FormatChange::FormatChange(const poly_flyweight<Format> &format) :
	mStreamFormat(InitialStreamFormat())
{
}
