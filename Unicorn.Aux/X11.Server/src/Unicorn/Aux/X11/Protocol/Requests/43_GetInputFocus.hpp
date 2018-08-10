#ifndef Unicorn_Aux_X11_Protocol_Requests_43_GetInputFocus_hpp
#define Unicorn_Aux_X11_Protocol_Requests_43_GetInputFocus_hpp

#include "Unicorn/Aux/X11/latin1.hpp"
#include "Unicorn/Aux/X11/InputFocusFallback.hpp"
#include "Unicorn/Aux/X11/Server.hpp"
#include "Unicorn/Aux/X11/Resources/Window.hpp"

#include "../Request.hpp"
#include "../Reply.hpp"

namespace Unicorn::Aux::X11::Protocol
{
	class GetInputFocus final :
		public Request
	{
		public:
			class Reply;

			GetInputFocus(const Client &client, const LowProtocol::RawRequest &request);
		protected:
			virtual std::unique_ptr<LowProtocol::RawRequest> Serialize(const Client &client) const override;
		private:
			uint8_t mPad;
	};

	class GetInputFocus::Reply final :
		public Protocol::Reply
	{
		public:
			Reply(Client &client, const LowProtocol::RawReply &reply);
			virtual ~Reply() = default;

			InputFocusFallback GetFallback() const;

			// TODO: InputFocusOption (smaller set) vs InputFocusedWindowOption (larger set)?
			InputFocusOption GetInputFocus() const;
		private:
			InputFocusFallback mFallback;
			InputFocusOption mInputFocus;
			std::array<uint8_t, 20> mPad;

			virtual std::unique_ptr<LowProtocol::RawReply> SerializeReply(const Client &client) const override final;
	};

	inline InputFocusFallback GetInputFocus::Reply::GetFallback() const
	{
		return mFallback;
	}

	inline InputFocusOption GetInputFocus::Reply::GetInputFocus() const
	{
		return mInputFocus;
	}
}

#endif
