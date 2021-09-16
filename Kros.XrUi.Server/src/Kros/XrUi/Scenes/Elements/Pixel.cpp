#include "Pixel.hpp"

using namespace Kros::XrUi;
using namespace Kros::XrUi::Scenes;

namespace
{
	AttributeDefinition RedDef { "Red" };
	AttributeDefinition GreenDef { "Green" };
	AttributeDefinition BlueDef { "Blue" };
	AttributeDefinition AlphaDef { "Alpha" };
	AttributeDefinition DepthDef { "Depth" };
	AttributeDefinition StencilDef { "Stencil" };
}

Attribute Scenes::Red { &RedDef };
Attribute Scenes::Green { &GreenDef };
Attribute Scenes::Blue { &BlueDef };
Attribute Scenes::Alpha { &AlphaDef };
Attribute Scenes::Depth { &DepthDef };
Attribute Scenes::Stencil { &StencilDef };
