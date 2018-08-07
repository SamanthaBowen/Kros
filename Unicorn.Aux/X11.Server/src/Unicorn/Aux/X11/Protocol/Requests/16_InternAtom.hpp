#ifndef Unicorn_Aux_X11_Protocol_Requests_16_InternAtom_hpp
#define Unicorn_Aux_X11_Protocol_Requests_16_InternAtom_hpp

#include "Unicorn/Aux/X11/latin1.hpp"
#include "Unicorn/Aux/X11/Atoms/Atom.hpp"

#include "../Request.hpp"
#include "../Reply.hpp"

namespace Unicorn::Aux::X11::Protocol
{
	class InternAtom final :
		public Request
	{
		public:
			class Reply;

			InternAtom(const Client &client, const LowProtocol::RawRequest &request);

			bool GetOnlyIfExists() const;
			const latin1 &GetName() const;
		protected:
			virtual std::unique_ptr<LowProtocol::RawRequest> Serialize(const Client &client) const override;
		private:
			bool mOnlyIfExists;
			latin1 mName;
			std::array<uint8_t, 2> mPad;
	};

	class InternAtom::Reply final :
		public Protocol::Reply
	{
		public:
			Reply(Client &client, const LowProtocol::RawReply &reply);
			virtual ~Reply() = default;

			uint32_t GetAtomId() const;
		private:
			std::array<uint8_t, 1> mPad0;
			uint32_t mAtomId;
			std::array<uint8_t, 20> mPad1;

			virtual std::unique_ptr<LowProtocol::RawReply> SerializeReply(const Client &client) const override final;
	};

	inline bool InternAtom::GetOnlyIfExists() const
	{
		return mOnlyIfExists;
	}

	inline const latin1 &InternAtom::GetName() const
	{
		return mName;
	}

	inline uint32_t InternAtom::Reply::GetAtomId() const
	{
		return mAtomId;
	}
}

#endif
