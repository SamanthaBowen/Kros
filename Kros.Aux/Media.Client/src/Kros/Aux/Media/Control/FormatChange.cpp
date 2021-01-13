#include "FormatChange.hpp"

#include "Kros/Aux/Media/InitialStreamFormat.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Aux::Media;
using namespace Kros::Aux::Media::Control;

FormatChange::FormatChange() :
	mStreamFormat(InitialStreamFormat())
{
}

FormatChange::FormatChange(const poly_flyweight<Format> &format) :
	mStreamFormat(InitialStreamFormat())
{
}
