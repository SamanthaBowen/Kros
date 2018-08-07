#ifndef Unicorn_Aux_X11_Protocol_Requests_55_CreateGc_hpp
#define Unicorn_Aux_X11_Protocol_Requests_55_CreateGc_hpp

#include "Unicorn/Aux/X11/latin1.hpp"
#include "Unicorn/Aux/X11/Resources/GraphicsContext.hpp"

#include "../Request.hpp"
#include "../Reply.hpp"

namespace Unicorn::Aux::X11::Protocol
{
	class CreateGc final :
		public Request
	{
		public:
			class Reply;

			CreateGc(Client &client, const LowProtocol::RawRequest &request);

			uint32_t GetId() const;
			Drawable *GetDrawable() const;
			const GraphicsContextOptions &GetOptions() const;
		protected:
			virtual std::unique_ptr<LowProtocol::RawRequest> Serialize(const Client &client) const override;
		private:
			uint32_t mId;
			Drawable *mDrawable;
			GraphicsContextOptions mOptions;
	};

	inline uint32_t CreateGc::GetId() const
	{
		return mId;
	}

	inline Drawable *CreateGc::GetDrawable() const
	{
		return mDrawable;
	}

	inline const GraphicsContextOptions &CreateGc::GetOptions() const
	{
		return mOptions;
	}
}

#endif
