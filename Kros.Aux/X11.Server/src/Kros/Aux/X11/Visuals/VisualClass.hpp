#ifndef Kros_Aux_X11_VisualClass_hpp
#define Kros_Aux_X11_VisualClass_hpp

namespace Kros
{
namespace Aux
{
namespace X11
{
	enum class VisualClass :
		uint8_t
	{
		// TODO: Rename these.
		StaticGray	= 0,
		GrayScale	= 1,
		StaticColor	= 2,
		PseudoColor	= 3,
		TrueColor	= 4,
		DirectColor	= 5,
	};
}
}
}

#endif
