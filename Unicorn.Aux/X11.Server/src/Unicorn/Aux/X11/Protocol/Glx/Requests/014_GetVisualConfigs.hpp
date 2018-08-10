#ifndef Unicorn_Aux_X11_Protocol_Glx_Requests_014_GetVisualConfigs_hpp
#define Unicorn_Aux_X11_Protocol_Glx_Requests_014_GetVisualConfigs_hpp

#include <vector>

#include "Unicorn/Aux/X11/Screen.hpp"
#include "Unicorn/Aux/X11/Visuals/VisualGlxInfo.hpp"

#include "Unicorn/Aux/X11/Protocol/Reply.hpp"
#include "Unicorn/Aux/X11/Protocol/Glx/Request.hpp"

namespace Unicorn::Aux::X11::Protocol::Glx
{
	class GetVisualConfigs final :
		public Glx::Request
	{
		public:
			class Reply;

			GetVisualConfigs(Client &client, const LowProtocol::RawRequest &request);

			Screen *GetScreen() const;
		protected:
			virtual LowProtocol::Blob<LowProtocol::ArbitrarySize> SerializeGlx(const Client &client) const override;
		private:
			Screen *mScreen;
	};

	class GetVisualConfigs::Reply final :
		public Protocol::Reply
	{
		public:
			Reply(Client &client, const LowProtocol::RawReply &reply);
			virtual ~Reply() = default;

			const std::vector<std::pair<Visual*, VisualGlxInfo>> &GetVisualGlxInfos() const;
		private:
			uint8_t mPad0;
			uint32_t mAttributeCountPerVisual;
			std::array<uint8_t, 16> mPad1;
			std::vector<std::pair<Visual*, VisualGlxInfo>> mVisualGlxInfoPairs;

			virtual std::unique_ptr<LowProtocol::RawReply> SerializeReply(const Client &client) const override final;
	};

	inline Screen *GetVisualConfigs::GetScreen() const
	{
		return mScreen;
	}

	inline const std::vector<std::pair<Visual*, VisualGlxInfo>> &GetVisualConfigs::Reply::GetVisualGlxInfos() const
	{
		return mVisualGlxInfoPairs;
	}
}

#endif
