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

		// Primitives				 (011__)
		Primitive1Byte				= 00110,
		Primitive2ByteNative		= 00120,
		Primitive2ByteLittle		= 00121,
		Primitive2ByteBig			= 00122,
		Primitive4ByteNative		= 00130,
		Primitive4ByteLittle		= 00131,
		Primitive4ByteBig			= 00132,
		Primitive8ByteNative		= 00140,
		Primitive8ByteLittle		= 00141,
		Primitive8ByteBig			= 00142,

		// Arrays #_ of _			 (012__)
		ArrayWithLength1Byte		= 00210,
		ArrayWithLength2ByteNative	= 00220,
		//ArrayWithLength2ByteLittle	= 00221,
		//ArrayWithLength2ByteBig		= 00222,
		ArrayWithLength4ByteNative	= 00230,
		//ArrayWithLength4ByteLittle	= 00231,
		//ArrayWithLength4ByteBig		= 00232,
		ArrayWithLength8ByteNative	= 00240,
		ArrayWithLength8ByteLittle	= 00241,
		ArrayWithLength8ByteBig		= 00242,

		// Lists with _ Count of _	 (013__)
		ListWithLength1Byte			= 00310,
		ListWithLength2ByteNative	= 00320,
		//ListWithLength2ByteLittle	= 00321,
		//ListWithLength2ByteBig		= 00322,
		ListWithLength4ByteNative	= 00330,
		//ListWithLength4ByteLittle	= 00331,
		//ListWithLength4ByteBig		= 00332,
		ListWithLength8ByteNative	= 00340,
		ListWithLength8ByteLittle	= 00341,
		ListWithLength8ByteBig		= 00342,

		// Symbolic					 (021__)
		Symbol						= 02100,
		Expression					= 02201,

		// Remote Reference			 (022__)
		RemoteReference				= 02200,

		// Tagged Objects			 (023__)
		EncodingTaggedObject		= 02300,
	};
}
}
}
}
}

#endif
