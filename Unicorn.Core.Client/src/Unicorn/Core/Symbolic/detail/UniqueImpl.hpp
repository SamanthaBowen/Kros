#ifndef Unicorn_Core_Symbolic_detail_UniqueImpl_hpp
#define Unicorn_Core_Symbolic_detail_UniqueImpl_hpp

#include <memory>

#include "Unicorn/Core/RemoteObject.hpp"

namespace Unicorn
{
namespace Core
{
	namespace Symbolic
	{
	namespace detail
	{
		class UniqueImpl :
			public RemoteObject
		{
			public:
				virtual ~UniqueImpl() = default;
			protected:
				UniqueImpl(RemoteReference reference);
		};
	}
	}
}
}

#endif
