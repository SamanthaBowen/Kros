#ifndef Unicorn_Aux_X11_SetupHandler_hpp
#define Unicorn_Aux_X11_SetupHandler_hpp

#include <memory>
#include <Unicorn/Utils/Text/utf.hpp>

#include "Version.hpp"
#include "Protocol/Channel.hpp"

namespace Unicorn
{
namespace Aux
{
namespace X11
{
	class Client;

	namespace Protocol
	{
		class Channel;
	}

	/*!
		X11 Format:
			uint8 ByteOrder
			uint8 Pad0
			uint16 Version.Major
			uint16 Version.Minor
			string8 (len: uint16) AuthenticationProtocol
			string8 (len: uint16) AuthenticationData
			uint8[2] Pad1
	*/
	class SetupRequest
	{
		friend class Protocol::Channel;

		public:
			SetupRequest() = default;
			SetupRequest(SetupRequest &&obj) = default;

			~SetupRequest();
		private:
			struct Data
			{
				boost::endian::order ByteOrder;
				uint8_t Pad0;
				Version Version;
				std::string AuthenticationProtocol;
				std::string AuthenticationData;
				uint8_t Pad1[2];
				std::vector<char> Extra;
			} mData;
	};

	enum class SetupResult :
		uint8_t
	{
		Failed = 0,
		Success = 1,
		Authenticate = 2,
	};

	/*!
		X11 Format:
			uint8 Result
			string (len: uint8) Pad0
			uint16 Version.Major
			uint16 Version.Minor
			uitn16 AdditionalWordCount
	*/
	class SetupResponse
	{
		public:
			explicit SetupResponse(Protocol::Channel &channel);
			void Write(Protocol::Channel &channel);

			constexpr SetupResult GetResult() const;
			const std::string &GetReason() const;
		private:
			struct Data
			{
				SetupResult Result;
				std::string Reason;
				Version Version;
				uint16_t AdditionalWordCount;
				std::vector<char> Extra;
			} mData;
	};

	class SetupHandler
	{
		public:
			SetupResponse Handle(Client &client, const SetupRequest &request);
	};

	inline constexpr SetupResult SetupResponse::GetResult() const
	{
		return mData.Result;
	}

	inline const std::string &SetupResponse::GetReason() const
	{
		return mData.Reason;
	}
}
}
}

#endif
