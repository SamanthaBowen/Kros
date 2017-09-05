#ifndef Unicorn_Core_Symbolic_Codecs_ObjectCategory_hpp
#define Unicorn_Core_Symbolic_Codecs_ObjectCategory_hpp

namespace Unicorn
{
namespace Core
{
namespace Symbolic
{
namespace Codecs
{
	enum class ObjectCategory
	{
		// Null						 (0x0_)
		Null						= 0x00,

		// Object					 (0x1_)
		Object						= 0x10,

		// Misc Primitives			 (0x2_)
		Unit						= 0x20,
		Bool						= 0x21,

		// Signed Ints				 (0x3_)
		Int8						= 0x31,
		Int16						= 0x33,
		Int32						= 0x35,
		Int64						= 0x37,

		// Unsigned Ints			 (0x4_)
		UInt7						= 0x40,
		UInt8						= 0x41,
		UInt15						= 0x42,
		UInt16						= 0x43,
		UInt31						= 0x44,
		UInt32						= 0x45,
		UInt63						= 0x46,
		UInt64						= 0x47,

		// Floats Binary			 (0x5_)
		Float32						= 0x55,
		Float64						= 0x57,

		// Floats Decimal			 (0x6_)
		// Fixed Binary				 (0x7_)
		// Fixed Decimal			 (0x8_)

		// Text						 (0x9_)
		Unicode						= 0x90,

		// Basic Compound			 (0xA_)
		Array						= 0xA0,
		Tuple						= 0xA1,
		List						= 0xA2,

		// Misc Collections			 (0xB_)
		Set							= 0xB0,
		Map							= 0xB1,
		Orderedset					= 0xB2,
		Struct						= 0xB3,

		// Instance With Objects	 (0xC_)
		InstanceWithObject			= 0xC0,

		// Reflection				 (0xD_)
		Symbol						= 0xD0,
		Expression					= 0xD1,
		Type						= 0xD2,

		// Misc						 (0xE_)
		Optional					= 0xE0,

		// Remote Transient			 (0xF_)
		RemoteObject				= 0xF0,
	};
}
}
}
}

#endif
