#ifndef Unicorn_Aux_X11_Protocol_Glx_Requests_021_GetFBConfigs_hpp
#define Unicorn_Aux_X11_Protocol_Glx_Requests_021_GetFBConfigs_hpp

#include <vector>

#include "Unicorn/Aux/X11/Screen.hpp"
#include "Unicorn/Aux/X11/GlxFramebufferConfigs/GlxFramebufferConfig.hpp"

#include "Unicorn/Aux/X11/Protocol/Reply.hpp"
#include "Unicorn/Aux/X11/Protocol/Glx/Request.hpp"

namespace Unicorn::Aux::X11::Protocol::Glx
{
	class GetFBConfigs final :
		public Glx::Request
	{
		public:
			class Reply;

			GetFBConfigs(Client &client, const LowProtocol::RawRequest &request);

			Screen *GetScreen() const;
		protected:
			virtual LowProtocol::Blob<LowProtocol::ArbitrarySize> SerializeGlx(const Client &client) const override;
		private:
			Screen *mScreen;
	};

	class GetFBConfigs::Reply final :
		public Protocol::Reply
	{
		public:
			Reply(Client &client, const LowProtocol::RawReply &reply);
			virtual ~Reply() = default;

			const std::vector<GlxFramebufferConfigInfo> &GetFramebufferConfigInfos() const;
		private:
			uint8_t mPad0;
			uint32_t mAttributeCountPerFbConfig;
			std::array<uint8_t, 16> mPad1;
			std::vector<GlxFramebufferConfigInfo> mFbConfigInfos;

			virtual std::unique_ptr<LowProtocol::RawReply> SerializeReply(const Client &client) const override final;
	};

	inline Screen *GetFBConfigs::GetScreen() const
	{
		return mScreen;
	}

	inline const std::vector<GlxFramebufferConfigInfo> &GetFBConfigs::Reply::GetFramebufferConfigInfos() const
	{
		return mFbConfigInfos;
	}
}

#endif
