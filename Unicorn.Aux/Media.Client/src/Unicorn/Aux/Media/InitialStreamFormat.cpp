#include "InitialStreamFormat.hpp"

using namespace std;
using namespace Unicorn::Utils;
using namespace Unicorn::Aux::Media;

InitialStreamFormat::InitialStreamFormat() :
	StreamFormat({})
{
}

poly_flyweight<StreamFormat> InitialStreamFormat::GetElementFormat(Element element) const
{
	// TODO: Return null?
	return InitialStreamFormat(); // TODO: Rename to BlankStream, or EmptyStream, or something else?
}
