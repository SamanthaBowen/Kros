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

#ifndef Kros_Utils_ObservableContainers_observable_associative_container_hpp
#define Kros_Utils_ObservableContainers_observable_associative_container_hpp

#include <type_traits>
#include <boost/signals2/signal.hpp>

namespace Kros::Utils::ObservableContainers
{
	namespace detail
	{
		template <typename Container, typename Enable = void>
		class const_reverse_iterator_provider
		{
			private:
				using const_reverse_iterator = void;
		};

		template <typename Container>
		class const_reverse_iterator_provider<Container, std::void_t<typename Container::const_reverse_iterator>>
		{
			public:
				using const_reverse_iterator = typename Container::const_reverse_iterator;
		};
	}

	//! \brief A base class of observable versions of associative containers like set and unordered_set.
	template <typename Container>
	class observable_associative_container :
		public detail::const_reverse_iterator_provider<Container>
	{
		public:
			using container_type = Container;
			using key_type = typename Container::key_type;
			using value_type = typename Container::value_type;
			using size_type = typename Container::size_type;
			using const_reference = typename Container::const_reference;
			using const_iterator = typename Container::const_iterator;

			using removed_items = container_type;
			using added_items = container_type;
			using changed_handler = void(const removed_items &, const added_items &, bool);

			observable_associative_container(const observable_associative_container &obj) = delete;

			observable_associative_container();
			observable_associative_container(observable_associative_container &&obj);
			observable_associative_container(const Container &container);
			observable_associative_container(Container &&container);
			observable_associative_container(std::initializer_list<value_type> ilist);

			template <typename... Args>
			observable_associative_container(Args&&... args);

			observable_associative_container &operator=(const observable_associative_container &) = delete;
			observable_associative_container &operator=(observable_associative_container &&) = delete;

			const_iterator begin() const noexcept;
			const_iterator cbegin() const noexcept;
			const_iterator end() const noexcept;
			const_iterator cend() const noexcept;

			// TODO: Support if internal container provides.
			/*
			const_reverse_iterator rbegin() const noexcept;
			const_reverse_iterator crbegin() const noexcept;
			const_reverse_iterator rend() const noexcept;
			const_reverse_iterator crend() const noexcept;
			*/

			bool empty() const noexcept;
			size_type size() const noexcept;

			template <typename K>
			size_type count(const K &key) const;

			template <typename K>
			const_iterator find(const K &key) const;

			template <typename K>
			std::pair<const_iterator, const_iterator> equal_range(const K &key) const;

			template <typename K>
			const_iterator lower_bound(const K &key);

			template <typename K>
			const_iterator upper_bound(const K &key);

			/*!
				\brief Add a handler to handle the changed event.

				\param handler A handler with the same signiture as changed_handler.
			*/
			template <typename F>
			boost::signals2::connection connect_changed(F &&handler) const;
		protected:
			Container mInternal;
			mutable boost::signals2::signal<changed_handler> mChanged;
	};

	template <typename Container>
	observable_associative_container<Container>::observable_associative_container()
	{
	}

	template <typename Container>
	observable_associative_container<Container>::observable_associative_container(observable_associative_container &&obj) :
		mInternal(std::move(obj.mInternal)),
		mChanged(std::move(obj.mChanged))
	{
	}

	template <typename Container>
	observable_associative_container<Container>::observable_associative_container(const Container &container) :
		mInternal(container)
	{
	}

	template <typename Container>
	observable_associative_container<Container>::observable_associative_container(Container &&container) :
		mInternal(std::move(container))
	{
	}

	template <typename Container>
	observable_associative_container<Container>::observable_associative_container(std::initializer_list<value_type> ilist) :
		mInternal(ilist)
	{
	}

	template <typename Container>
	template <typename... Args>
	observable_associative_container<Container>::observable_associative_container(Args&&... args) :
		mInternal(std::forward<Args>(args)...)
	{
	}

	template <typename Container>
	typename observable_associative_container<Container>::const_iterator observable_associative_container<Container>::begin() const noexcept
	{
		return mInternal.begin();
	}

	template <typename Container>
	typename observable_associative_container<Container>::const_iterator observable_associative_container<Container>::cbegin() const noexcept
	{
		return mInternal.cbegin();
	}

	template <typename Container>
	typename observable_associative_container<Container>::const_iterator observable_associative_container<Container>::end() const noexcept
	{
		return mInternal.end();
	}

	template <typename Container>
	typename observable_associative_container<Container>::const_iterator observable_associative_container<Container>::cend() const noexcept
	{
		return mInternal.cend();
	}

	/*
	template <typename Container>
	typename observable_associative_container<Container>::const_reverse_iterator observable_associative_container<Container>::rbegin() const noexcept
	{
		return mInternal.rbegin();
	}

	template <typename Container>
	typename observable_associative_container<Container>::const_reverse_iterator observable_associative_container<Container>::crbegin() const noexcept
	{
		return mInternal.crbegin();
	}

	template <typename Container>
	typename observable_associative_container<Container>::const_reverse_iterator observable_associative_container<Container>::rend() const noexcept
	{
		return mInternal.rend();
	}

	template <typename Container>
	typename observable_associative_container<Container>::const_reverse_iterator observable_associative_container<Container>::crend() const noexcept
	{
		return mInternal.crend();
	}
	*/

	template <typename Container>
	bool observable_associative_container<Container>::empty() const noexcept
	{
		return mInternal.empty();
	}

	template <typename Container>
	typename observable_associative_container<Container>::size_type observable_associative_container<Container>::size() const noexcept
	{
		return mInternal.size();
	}

	template <typename Container>
	template <typename K>
	typename observable_associative_container<Container>::size_type observable_associative_container<Container>::count(const K &key) const
	{
		return mInternal.count(key);
	}

	template <typename Container>
	template <typename K>
	typename observable_associative_container<Container>::const_iterator observable_associative_container<Container>::find(const K &key) const
	{
		return mInternal.find(key);
	}

	template <typename Container>
	template <typename K>
	std::pair
	<
		typename observable_associative_container<Container>::const_iterator,
		typename observable_associative_container<Container>::const_iterator
	>
	observable_associative_container<Container>::equal_range(const K &key) const
	{
		return mInternal.equal_range(key);
	}

	template <typename Container>
	template <typename K>
	typename observable_associative_container<Container>::const_iterator observable_associative_container<Container>::lower_bound(const K &key)
	{
		return mInternal.lower_bound(key);
	}

	template <typename Container>
	template <typename K>
	typename observable_associative_container<Container>::const_iterator observable_associative_container<Container>::upper_bound(const K &key)
	{
		return mInternal.upper_bound(key);
	}

	template <typename Container>
	template <typename F>
	boost::signals2::connection observable_associative_container<Container>::connect_changed(F &&handler) const
	{
		return mChanged.connect(handler);
	}
}

#endif
