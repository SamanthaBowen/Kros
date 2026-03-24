/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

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
