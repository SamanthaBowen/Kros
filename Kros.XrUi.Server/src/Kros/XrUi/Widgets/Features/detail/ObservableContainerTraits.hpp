#ifndef Kros_XrUi_Widgets_Features_detail_ObservableContainerTraits_hpp
#define Kros_XrUi_Widgets_Features_detail_ObservableContainerTraits_hpp

#include <Kros/Utils/ObservableContainers/observable_associative_container.hpp>
#include <Kros/Utils/ObservableContainers/observable_sequence_container.hpp>

namespace Kros::XrUi::Widgets::Features::detail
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

#endif
