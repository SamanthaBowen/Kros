#include "FramingSpec.hpp"

using namespace std;
using namespace Kros::XrUi::Styling;

const FramingSpec FramingSpec::Unspecified {};

const FramingSpec FramingSpec::Inherit
{
	FramingFacesSpec::Inherit
};

Framing FramingSpec::Compute(const Framing *parent, Flow flow) const
{
	return
		Framing
		{
			Faces.Compute(parent ? &parent->Faces : nullptr, flow)
		};
}
