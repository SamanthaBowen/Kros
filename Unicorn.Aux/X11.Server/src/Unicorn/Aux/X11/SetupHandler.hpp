#ifndef Unicorn_Aux_X11_SetupHandler_hpp
#define Unicorn_Aux_X11_SetupHandler_hpp

#include <memory>
#include <Unicorn/Utils/Text/utf.hpp>

#include "Channel.hpp"
#include "Version.hpp"

namespace Unicorn
{
namespace Aux
{
namespace X11
{
	class Channel;

	/*!
		X11 Format:
			uint8 ByteOrder
			uint8 Pad0
			uint16 Version.Major
			uint16 Version.Minor
			string8 AuthenticationProtocol
			string8 AuthenticationData
			uint8[2] Pad1
	*/
	class SetupRequest
	{
		friend class X11::Channel;

		public:
			SetupRequest() = default;
			SetupRequest(SetupRequest &&obj) = default;

			//SetupRequest(const std::function<void(void*, size_t)> &read);
			//void Write(const std::function<void(const void*, size_t)> &write);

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
				std::unique_ptr<char[]> Extra;
			} mData;

			size_t GetAdditionalBytes() const;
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
			explicit SetupResponse(const std::function<void(void*, size_t)> &read);
			explicit SetupResponse(Channel &channel);
			//void Write(const std::function<void(const void*, size_t)> &write);
			void Write(Channel &channel);

			constexpr SetupResult GetResult() const;
		private:
			struct Data
			{
				SetupResult Result;
				std::string Reason;		// TODO: Length is uint8_t, not uint16_t.
				Version Version;
				uint16_t AdditionalWordCount;
				std::unique_ptr<char[]> Extra;
			} mData;
	};

	class SetupHandler
	{
		public:
			SetupResponse Handle(const SetupRequest &request);
	};

	inline constexpr SetupResult SetupResponse::GetResult() const
	{
		return mData.Result;
	}
}
}
}

#endif
