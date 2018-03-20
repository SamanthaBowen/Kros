#ifndef Unicorn_Aux_X11_SetupHandler_hpp
#define Unicorn_Aux_X11_SetupHandler_hpp

#include <memory>
#include <Unicorn/Utils/Text/utf.hpp>

namespace Unicorn
{
namespace Aux
{
namespace X11
{
	// Almost always 11.0.
	struct Version
	{
		uint16_t Major;
		uint16_t Minor;
	};

	class SetupRequest
	{
		public:
			SetupRequest(const std::function<void(void*, size_t)> &read);
			~SetupRequest();
			void Write(const std::function<void(const void*, size_t)> &write);
		private:
			enum class ByteOrder :
				uint8_t
			{
				BigEndian = 'B',
				LittleEndian = 'l'
			};

			struct Header
			{
				ByteOrder ByteOrder;
				uint8_t Pad0;
				Version Version;
				uint16_t AuthenticationProtocolLength;
				uint16_t AuthenticationDataLength;
				uint8_t Pad1[2];
			} mHeader;
			static_assert(sizeof(Header) == 12, "Wrong Size");

			Utils::Text::utf8 mAuthenticationProtocol;
			std::unique_ptr<char[]> mAuthenticationData;
			std::unique_ptr<char[]> mExtraExtra;
	};

	enum class SetupResult :
		uint8_t
	{
		Failed = 0,
		Success = 1,
	};

	class SetupResponse
	{
		public:
			SetupResponse(const std::function<void(void*, size_t)> &read);
			void Write(const std::function<void(const void*, size_t)> &write);

			constexpr SetupResult GetResult() const;
		private:
			struct Header
			{
				SetupResult Result;
				uint8_t ReasonLength;
				Version Version;
				uint16_t ExtraWordCount;
			} mHeader;
			static_assert(sizeof(Header) == 8, "Wrong Size");

			Utils::Text::utf8 mReason;
			std::unique_ptr<char[]> mExtraExtra;
	};

	class SetupHandler
	{
		public:
			SetupResponse Handle(const SetupRequest &request);
	};

	inline constexpr SetupResult SetupResponse::GetResult() const
	{
		return mHeader.Result;
	}
}
}
}

#endif
