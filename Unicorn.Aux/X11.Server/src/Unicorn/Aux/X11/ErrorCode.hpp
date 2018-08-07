#ifndef Unicorn_Aux_X11_ErrorCode_hpp
#define Unicorn_Aux_X11_ErrorCode_hpp

namespace Unicorn
{
namespace Aux
{
namespace X11
{
	// TODO: Move to Protocol?
	enum class ErrorCode :
		uint8_t
	{
		Success				=  0,
		BadRequest			=  1,
		BadValue			=  2,
		BadWindow			=  3,
		BadPixmap			=  4,
		BadAtom				=  5,
		BadCursor			=  6,
		BadFont				=  7,
		BadMatch			=  8,
		BadDrawable			=  9,
		BadAccess			= 10,
		BadAlloc			= 11,
		BadColor			= 12,
		BadGc				= 13,
		BadIdChoice			= 14,
		BadName				= 15,
		BadLength			= 16,
		BadImplementation	= 17,
	};

	inline constexpr ErrorCode FirstExtensionErrorCode = ErrorCode(128);
}
}
}

#endif
