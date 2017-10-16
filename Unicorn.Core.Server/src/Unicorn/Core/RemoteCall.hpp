#ifndef Unicorn_Core_RemoteContext_hpp
#define Unicorn_Core_RemoteContext_hpp

#include "WrapperContext.hpp"

namespace Unicorn
{
namespace Core
{
	class RemoteCall :
		public WrapperContext
	{
		public:
			RemoteCall(const std::shared_ptr<Context> &calledContext, const std::shared_ptr<Context> &callingContext);
			virtual ~RemoteCall() = default;

			std::shared_ptr<Context> GetCallingContext();
		private:
			std::shared_ptr<Context> mCallingContext;
	};
}
}

#endif
