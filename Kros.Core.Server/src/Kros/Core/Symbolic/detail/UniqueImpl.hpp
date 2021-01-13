#ifndef Kros_Core_Symbolic_detail_UniqueImpl_hpp
#define Kros_Core_Symbolic_detail_UniqueImpl_hpp

#include <memory>

#include "Kros/Core/RemoteObject.hpp"

namespace Kros
{
namespace Core
{
	class Runtime;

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
				std::shared_ptr<Runtime> mRuntime;

				UniqueImpl(std::shared_ptr<Runtime> &&runtime);
		};
	}
	}
}
}

#endif
