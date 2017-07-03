#ifndef Unicorn_Utils_Events_provider_hpp
#define Unicorn_Utils_Events_provider_hpp

#include "event.hpp"

namespace Unicorn
{
namespace Utils
{
namespace Events
{
	template <typename F>
	class provider;

	template <typename TReturn, typename... TArgs>
	class provider<TReturn(TArgs...)> :
		public event<TReturn(TArgs...)>
	{
		public:
			~provider() = default;

			TReturn operator()(TArgs... args)
			{
				return event<TReturn(TArgs...)>::invoke(args...);
			}
	};
}
}
}

#endif
