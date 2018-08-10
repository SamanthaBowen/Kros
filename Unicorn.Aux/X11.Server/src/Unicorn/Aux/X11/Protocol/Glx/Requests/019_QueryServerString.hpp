#ifndef Unicorn_Aux_X11_Protocol_Glx_Requests_019_QueryServerString_hpp
#define Unicorn_Aux_X11_Protocol_Glx_Requests_019_QueryServerString_hpp

#include "Unicorn/Aux/X11/Screen.hpp"
#include "Unicorn/Aux/X11/Protocol/Reply.hpp"
#include "Unicorn/Aux/X11/Protocol/Glx/Request.hpp"

namespace Unicorn::Aux::X11::Protocol::Glx
{
	enum class ServerStringId :
		uint32_t
	{
	};

	class QueryServerString final :
		public Glx::Request
	{
		public:
			class Reply;

			QueryServerString(Client &client, const LowProtocol::RawRequest &request);

			Screen *GetScreen() const;
			ServerStringId GetStringId() const;
		protected:
			virtual LowProtocol::Blob<LowProtocol::ArbitrarySize> SerializeGlx(const Client &client) const override;
		private:
			Screen *mScreen;
			ServerStringId mStringId;
	};

	class QueryServerString::Reply final :
		public Protocol::Reply
	{
		public:
			Reply(Client &client, const LowProtocol::RawReply &reply);
			virtual ~Reply() = default;

			const std::string &GetString() const;
		private:
			uint8_t mPad0;
			std::array<uint8_t, 4> mPad1;
			std::array<uint8_t, 16> mPad2;

			// TODO: Determine encoding.
			std::string mString;

			virtual std::unique_ptr<LowProtocol::RawReply> SerializeReply(const Client &client) const override final;
	};

	inline Screen *QueryServerString::GetScreen() const
	{
		return mScreen;
	}

	inline ServerStringId QueryServerString::GetStringId() const
	{
		return mStringId;
	}

	inline const std::string &QueryServerString::Reply::GetString() const
	{
		return mString;
	}
}

#endif
