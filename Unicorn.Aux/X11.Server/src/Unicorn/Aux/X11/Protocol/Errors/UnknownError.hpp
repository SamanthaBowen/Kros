#ifndef Unicorn_Aux_X11_Protocol_Errors_UnknownError_hpp
#define Unicorn_Aux_X11_Protocol_Errors_UnknownError_hpp

#include "../Error.hpp"

namespace Unicorn
{
namespace Aux
{
namespace X11
{
namespace Protocol
{
	class UnknownError final :
		public Error
	{
		public:
			UnknownError(const Client &client, const LowProtocol::RawError &error);
		protected:
			virtual std::unique_ptr<LowProtocol::RawError> SerializeError(const Client &client) const override;
		private:
			LowProtocol::Blob<1> mPad0;
			LowProtocol::Blob<20> mPad1;
	};
}
}
}
}

#endif
