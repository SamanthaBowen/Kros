#include "Framing.hpp"

using namespace std;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Styling;

BoxThickness Framing::GetThickness() const
{
	return Faces.GetThickness();
}
