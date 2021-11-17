#ifndef Kros_XrUi_Scenes_PrimitiveFaces_hpp
#define Kros_XrUi_Scenes_PrimitiveFaces_hpp

namespace Kros::XrUi::Scenes
{
	enum class PrimitiveFaces :
		uint8_t
	{
		None	= 0x0,
		Front	= 0x1,
		Back	= 0x2,
		Both	= Front | Back,
	};
}

#endif
