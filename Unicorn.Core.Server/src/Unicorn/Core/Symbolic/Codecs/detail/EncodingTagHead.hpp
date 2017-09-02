#ifndef Unicorn_Core_Symbolic_Codecs_detail_EncodingTagHead_hpp
#define Unicorn_Core_Symbolic_Codecs_detail_EncodingTagHead_hpp

namespace Unicorn
{
namespace Core
{
namespace Symbolic
{
namespace Codecs
{
namespace detail
{
	enum class EncodingTagHead :
		uint8_t
	{
		// NOTE: Constants are Octal

		// Primitives				 (0x1_)
		Primitive1Byte				= 0x10,
		Primitive2ByteNative		= 0x12,
		Primitive4ByteNative		= 0x13,
		Primitive8ByteNative		= 0x14,

		// Arrays #_ of _			 (0x2_)
		ArrayWithLength1Byte		= 0x20,
		ArrayWithLength2ByteNative	= 0x21,
		ArrayWithLength4ByteNative	= 0x22,
		ArrayWithLength8ByteNative	= 0x23,

		// Lists with _ Count of _	 (0x3_)
		ListWithLength1Byte			= 0x30,
		ListWithLength2ByteNative	= 0x31,
		ListWithLength4ByteNative	= 0x32,
		ListWithLength8ByteNative	= 0x33,

		// Symbolic					 (0x5_)
		Symbol						= 0x50,
		Expression					= 0x51,

		// Remote Reference			 (0x6_)
		RemoteReference				= 0x60,

		// Tagged Objects			 (0x7_)
		EncodingTaggedObject		= 0x70,
		TypeTaggedObject			= 0x71,

		// Special Values			 (0xf_)
		Uninitialized				= 0xff,
	};
}
}
}
}
}

#endif
