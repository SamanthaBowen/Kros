#ifndef Unicorn_Aux_X11_Protocol_Requests_98_QueryExtension_hpp
#define Unicorn_Aux_X11_Protocol_Requests_98_QueryExtension_hpp

#include "Unicorn/Aux/X11/latin1.hpp"

#include "../Request.hpp"
#include "../Reply.hpp"

namespace Unicorn::Aux::X11::Protocol
{
	class QueryExtension final :
		public Request
	{
		public:
			class Reply;

			QueryExtension(const Client &client, const LowProtocol::RawRequest &request);

			const latin1 &GetName() const;
		protected:
			virtual std::unique_ptr<LowProtocol::RawRequest> Serialize(const Client &client) const override;
		private:
			std::array<uint8_t, 1> mPad0;
			std::array<uint8_t, 2> mPad1;
			latin1 mName;
	};

	class QueryExtension::Reply final :
		public Protocol::Reply
	{
		public:
			Reply(Client &client, const LowProtocol::RawReply &reply);
			virtual ~Reply() = default;

			bool GetIsPresent() const;
			MajorOpcode GetMajorOpcode() const;
			ResponseType GetEventCodesBase() const;
			ErrorCode GetErrorCodesBase() const;
		private:
			std::array<uint8_t, 1> mPad0;
			bool mIsPresent;
			MajorOpcode mMajorOpcode;
			ResponseType mEventCodesBase;
			ErrorCode mErrorCodesBase;
			std::array<uint8_t, 20> mPad1;

			virtual std::unique_ptr<LowProtocol::RawReply> SerializeReply(const Client &client) const override final;
	};

	inline const latin1 &QueryExtension::GetName() const
	{
		return mName;
	}

	inline bool QueryExtension::Reply::GetIsPresent() const
	{
		return mIsPresent;
	}

	inline MajorOpcode QueryExtension::Reply::GetMajorOpcode() const
	{
		return mMajorOpcode;
	}

	inline ResponseType QueryExtension::Reply::GetEventCodesBase() const
	{
		return mEventCodesBase;
	}

	inline ErrorCode QueryExtension::Reply::GetErrorCodesBase() const
	{
		return mErrorCodesBase;
	}
}

#endif
