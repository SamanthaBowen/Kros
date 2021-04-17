#include "ModelStyle.hpp"

using namespace std;
using namespace Kros::XrUi::Styling;

const ModelStyleSpec ModelStyleSpec::Unspecified {};

const ModelStyleSpec ModelStyleSpec::Inherit
{
	MaterialSpec::Inherit,
	MaterialSpec::Inherit,
	MaterialSpec::Inherit
};

