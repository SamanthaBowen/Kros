#ifndef Unicorn_Aux_X11_Protocol_Requests_20_GetProperty_hpp
#define Unicorn_Aux_X11_Protocol_Requests_20_GetProperty_hpp

#include "Unicorn/Aux/X11/latin1.hpp"
#include "Unicorn/Aux/X11/Any.hpp"
#include "Unicorn/Aux/X11/Atoms/Atom.hpp"
#include "Unicorn/Aux/X11/Resources/Window.hpp"
#include "../Request.hpp"
#include "../Reply.hpp"

namespace Unicorn::Aux::X11::Protocol
{
	class GetProperty final :
		public Request
	{
		public:
			class Reply;

			GetProperty(Client &client, const LowProtocol::RawRequest &request);

			bool GetDelete() const;
			Window *GetWindow() const;

			// TODO: Fix Name Conflict Problem
			Atom *GetProperty_() const;

			uint32_t GetOffsetInWords() const;
			uint32_t GetLengthInWords() const;
		protected:
			virtual std::unique_ptr<LowProtocol::RawRequest> Serialize(const Client &client) const override;
		private:
			bool mDelete;
			Window *mWindow;
			Atom *mProperty;
			Atom *mType;
			uint32_t mOffsetInWords;
			uint32_t mLengthInWords;
	};

	class GetProperty::Reply final :
		public Protocol::Reply
	{
		public:
			Reply(Client &client, const LowProtocol::RawReply &reply);
			virtual ~Reply() = default;

			uint32_t GetBytesAfter() const;
			const Any &GetValue() const;
		private:
			uint32_t mBytesAfter;
			std::array<uint8_t, 12> mPad;
			Any mValue;

			virtual std::unique_ptr<LowProtocol::RawReply> SerializeReply(const Client &client) const override final;
	};

	inline bool GetProperty::GetDelete() const
	{
		return mDelete;
	}

	inline Window *GetProperty::GetWindow() const
	{
		return mWindow;
	}

	inline Atom *GetProperty::GetProperty_() const
	{
		return mProperty;
	}

	inline uint32_t GetProperty::GetOffsetInWords() const
	{
		return mOffsetInWords;
	}

	inline uint32_t GetProperty::GetLengthInWords() const
	{
		return mLengthInWords;
	}

	inline uint32_t GetProperty::Reply::GetBytesAfter() const
	{
		return mBytesAfter;
	}

	inline const Any &GetProperty::Reply::GetValue() const
	{
		return mValue;
	}
}

#endif
