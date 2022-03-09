#include "FallbackMaterial.hpp"

#include "SolidColorMaterial.hpp"

using namespace std;
using namespace Kros::Aux::Graphics::Colors;
using namespace Kros::XrUi::Scenes;

ForwardShadingMaterial FallbackMaterial::GetForwardShadingMaterial() const
{
	return SolidColorMaterial(Color(1, 1, 1)).GetForwardShadingMaterial();
}
