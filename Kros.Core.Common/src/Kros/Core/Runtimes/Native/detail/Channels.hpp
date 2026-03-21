#ifndef Kros_Core_Runtimes_Native_detail_Channels_hpp
#define Kros_Core_Runtimes_Native_detail_Channels_hpp

namespace Kros::Core::Native::detail
{
	constexpr const char SystemSocketPath[] = "/tmp/.Kros/System.socket";

	enum class Command :
		uint8_t
	{
		Close							= 0x00,
		Cancel							= 0x01,
		Clone							= 0x02,
		GetContext						= 0x03,
		// TODO: SetContext				= 0x04,
		ReadEvent						= 0x05,
		// Symbolic
		GetInterfaceDefinition			= 0x10,
		GetOpaqueClassOpaqueId			= 0x11,
		GetOpaqueClass					= 0x12,
		ReleaseOpaqueStub				= 0x13,
		ReleaseOpaqueAccess				= 0x14,
		Invoke							= 0x15,
		CreateRuntimeOpaqueProcFunc		= 0x16,
		RespondToDelegatedEvaluation	= 0x17,
		NameAppInstanceOpaqueProcFunc	= 0x18,
	};

	enum class ResponseType :
		uint8_t
	{
		Result				= 0x00,
		Exception			= 0x01,
	};

	enum class EventType :
		uint8_t
	{
		None							= 0x00,
		InterfaceDefined				= 0x01,
		DelegatedEvaluation				= 0x02,
		RuntimeProvidedOpaqueReleased	= 0x03,
	};
}

#endif
