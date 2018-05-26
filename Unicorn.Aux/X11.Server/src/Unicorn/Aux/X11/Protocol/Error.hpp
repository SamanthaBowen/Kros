#ifndef Unicorn_Aux_X11_Protocol_Error_hpp
#define Unicorn_Aux_X11_Protocol_Error_hpp

#include "Response.hpp"

namespace Unicorn
{
namespace Aux
{
namespace X11
{
namespace Protocol
{
	class Error :
		public Response
	{
		public:
			virtual LowProtocol::RawResponsePtr Serialize(const Client &client) const override final;

			ErrorCode GetErrorCode() const;
			uint32_t GetResourceId() const;
			MajorOpcode GetMajorOpcode() const;
			uint16_t GetMinorOpcode() const;
		protected:
			Error(const Client &client, const LowProtocol::RawError &error);

			virtual std::unique_ptr<LowProtocol::RawError> SerializeError(const Client &client) const = 0;
		private:
			ErrorCode mErrorCode;
			uint32_t mResourceId;
			MajorOpcode mMajorOpcode;
			uint16_t mMinorOpcode;
	};

	inline ErrorCode Error::GetErrorCode() const
	{
		return mErrorCode;
	}

	inline uint32_t Error::GetResourceId() const
	{
		return mResourceId;
	}

	inline MajorOpcode Error::GetMajorOpcode() const
	{
		return mMajorOpcode;
	}

	inline uint16_t Error::GetMinorOpcode() const
	{
		return mMinorOpcode;
	}
}
}
}
}

#endif
