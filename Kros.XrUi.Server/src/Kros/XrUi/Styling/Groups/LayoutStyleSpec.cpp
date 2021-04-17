#include "LayoutStyleSpec.hpp"

using namespace std;
using namespace Kros::XrUi::Styling;

const LayoutStyleSpec LayoutStyleSpec::Unspecified
{
	SizeSpec::Unspecified,			// Size
	ResizabilitySpec::Unspecified,	// Resizing
	BoxThicknessSpec::Unspecified,	// Margin
	BoxThicknessSpec::Unspecified,	// Padding
	FramingSpec::Unspecified,		// Framing
};

const LayoutStyleSpec LayoutStyleSpec::Inherit
{
	SizeSpec::Inherit,			// Size
	ResizabilitySpec::Inherit,	// Resizing
	BoxThicknessSpec::Inherit,	// Margin
	BoxThicknessSpec::Inherit,	// Padding
	FramingSpec::Inherit,		// Framing
};