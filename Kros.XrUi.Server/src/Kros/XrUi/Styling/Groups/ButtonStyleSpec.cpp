#include "ButtonStyleSpec.hpp"

using namespace std;
using namespace Kros::XrUi::Styling;

const ButtonStyleSpec ButtonStyleSpec::Unspecified {};

const ButtonStyleSpec ButtonStyleSpec::Inherit
{
	ButtonLengthSpec::Inherit,
	ButtonLengthSpec::Inherit,
	ButtonLengthSpec::Inherit,
	ButtonLengthSpec::Inherit,
	ButtonSlotPaddingSpec::Inherit,
	MaterialSpec::Inherit
};
