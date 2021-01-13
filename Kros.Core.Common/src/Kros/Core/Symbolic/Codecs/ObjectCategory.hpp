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
	enum class ObjectCategory :
		unsigned char
	{
		// Null						 (0x0_)
		Null						= 0x00,

		// Misc Primitives			 (0x1_)
		Unit						= 0x10,
		Bool						= 0x11,

		// Integers					 (0x2_)
		Int64						= 0x20,
		UInt64						= 0x21,

		// Floating Binary			 (0x3_)
		Float64						= 0x30,

		// Floating Decimal			 (0x4_)
		// Fixed Binary				 (0x5_)
		// Fixed Decimal			 (0x6_)

		// Text						 (0x7_)
		Unicode						= 0x70,

		// Compound					 (0x8_)
		Array						= 0x80,
		List						= 0x81,
		Set							= 0x82,
		Struct						= 0x83,

		// Reflection				 (0x9_)
		Symbol						= 0x90,
		Expression					= 0x91,

		// Unique					 (0xA_)
		Namespace					= 0xA0,
		Function					= 0xA1,
		Procedure					= 0xA2,

		// Custom					 (0xE_)
		InstanceWithCanonical		= 0xE0,
		ReferencedTransient			= 0xE1,
	};
}
}
}
}

#endif
