#ifndef Kros_Core_Runtimes_Native_detail_Channels_hpp
#define Kros_Core_Runtimes_Native_detail_Channels_hpp

namespace Kros::Core::Native::detail
{
	constexpr const char SystemSocketPath[] = "/tmp/.Kros/System.socket";

	enum class Command :
		uint8_t
	{
		Cancel					= 0x00,
		Clone					= 0x01,
		GetContext				= 0x02,
		// TODO: SetContext		= 0x03,
		ReadEvent				= 0x04,
		// Symbolic
		GetInterfaceDefinition	= 0x10,
		GetOpaqueClassOpaqueId	= 0x11,
		GetOpaqueClass			= 0x12,
		ReleaseOpaque			= 0x13,
		Invoke					= 0x14,
	};

	enum class EventType :
		uint8_t
	{
		None				= 0x00,
		Result				= 0x01,
		Exception			= 0x02,
		InterfaceDefined	= 0x10,
	};
}

#endif
