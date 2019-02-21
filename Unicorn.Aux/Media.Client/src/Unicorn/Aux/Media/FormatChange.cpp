#include "FormatChange.hpp"

#include "InitialStreamFormat.hpp"

using namespace std;
using namespace Unicorn::Utils;
using namespace Unicorn::Aux::Media;

FormatChange::FormatChange(FormatChange &&other) :
	mStreamFormat(std::move(other.mStreamFormat))
{
}

FormatChange::FormatChange(const poly_flyweight<Format> &format) :
	mStreamFormat(InitialStreamFormat())
{
}
