#include "LayoutStyle.hpp"

#include <boost/qvm/vec_operations.hpp>

using namespace std;
using namespace boost::qvm;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Styling;

namespace
{
	SizeLengthSemiresolved Semiresolve(SizeLengthComputed sizeLength, Length sizeDelta, Length preferred)
	{
		if (const auto *option = get_if<SizeLengthComputedOption>(&sizeLength))
		{
			switch (*option)
			{
				case SizeLengthComputedOption::Auto:
					return preferred + sizeDelta;
			}

			throw invalid_argument("Invalid Enum Value");
		}
		else if (const auto *length = get_if<Length>(&sizeLength))
			return *length + sizeDelta;
		else if (const auto *ratio = get_if<SizeLengthContainerRatio>(&sizeLength))
			return *ratio;

		throw bad_variant_access();
	}
}

BoxThickness LayoutStyle::GetArrangementBoxThickness() const
{
	return Margin + Framing.GetThickness() + Padding;
}

vec<Length, 3> LayoutStyle::GetArrangementSizeDelta() const
{
	return Margin.GetSizeDelta() + Framing.GetThickness().GetSizeDelta() + Padding.GetSizeDelta();
}

SizeSemiresolved LayoutStyle::GetSemiresolvedArrangementSize(vec<Length, 3> preferredSize) const
{
	const auto sizeDelta = GetArrangementSizeDelta();

	return
		{
			Semiresolve(X(Size), X(sizeDelta), X(preferredSize)),
			Semiresolve(Y(Size), Y(sizeDelta), Y(preferredSize)),
			Semiresolve(Z(Size), Z(sizeDelta), Z(preferredSize))
		};
}
