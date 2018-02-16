#ifndef Unicorn_Xr_Widgets_Features_detail_ObservableContainerTraits_hpp
#define Unicorn_Xr_Widgets_Features_detail_ObservableContainerTraits_hpp

#include <Unicorn/Utils/ObservableContainers/observable_associative_container.hpp>
#include <Unicorn/Utils/ObservableContainers/observable_sequence_container.hpp>

namespace Unicorn
{
namespace Xr
{
namespace Widgets
{
namespace Features
{
namespace detail
{
	template <typename Container, typename Enable = void>
	struct ObservableContainerTraits
	{
		/*
		template <typename... TCollectionChangedArgs>
		static inline boost::signals2::connection ConnectChanged
		(
			Container &container,
			std::function<void(TCollectionChangedArgs...)> handler
		)
		{
			return boost::signals2::connection();
		}
		*/
	};

	template <typename Container>
	struct ObservableContainerTraits
	<
		Container,
		std::void_t
		<
			typename Container::changed_handler,
			decltype(std::declval<Container>().connect_changed(std::declval<typename Container::changed_handler>()))
		>
	>
	{
		using changed_handler = typename Container::changed_handler;

		static inline boost::signals2::connection ConnectChanged
		(
			Container &container,
			std::function<changed_handler> handler
		)
		{
			return container.connect_changed(handler);
		}
	};
}
}
}
}
}

#endif
