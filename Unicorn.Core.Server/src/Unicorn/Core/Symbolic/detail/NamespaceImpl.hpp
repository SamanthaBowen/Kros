#ifndef Unicorn_Core_Symbolic_detail_NamespaceImpl_hpp
#define Unicorn_Core_Symbolic_detail_NamespaceImpl_hpp

#include "UniqueImpl.hpp"

namespace Unicorn
{
namespace Core
{
namespace Symbolic
{
namespace detail
{
	class NamespaceImpl :
		public UniqueImpl
	{
		public:
			static std::shared_ptr<NamespaceImpl> GetRootNamespace();
		private:
			inline NamespaceImpl(std::shared_ptr<Runtime> &&runtime, RemoteReference remoteReference) :
				UniqueImpl(std::move(runtime), remoteReference)
			{
			}
	};
}
}
}
}

#endif
