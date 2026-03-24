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

#ifndef Kros_Utils_ObservableContainers_observable_sequence_container_hpp
#define Kros_Utils_ObservableContainers_observable_sequence_container_hpp

#include <boost/range/iterator_range_core.hpp>
#include <boost/range/irange.hpp>
#include <boost/signals2/signal.hpp>

namespace Kros::Utils::ObservableContainers
{
	//! \brief A base class of observable versions of sequence containers like list and vector.
	template <typename Container>
	class observable_sequence_container
	{
		public:
			using container_type = Container;
			using value_type = typename Container::value_type;
			using size_type = typename Container::size_type;
			using const_reference = typename Container::const_reference;
			using const_iterator = typename Container::const_iterator;
			using const_reverse_iterator = typename Container::const_reverse_iterator;

			using removed_items = Container;
			using added_items = boost::iterator_range<const_iterator>;
			using invalided_iterator_indexes = boost::integer_range<size_type>;
			using changed_handler = void(size_type, const removed_items &, added_items, const invalided_iterator_indexes &);

			observable_sequence_container(const observable_sequence_container &obj) = delete;

			observable_sequence_container();
			observable_sequence_container(observable_sequence_container &&obj);
			observable_sequence_container(const Container &container);
			observable_sequence_container(Container &&container);
			observable_sequence_container(std::initializer_list<value_type> ilist);

			template <typename... Args>
			observable_sequence_container(Args&&... args);

			observable_sequence_container &operator=(const observable_sequence_container &) = delete;
			observable_sequence_container &operator=(observable_sequence_container &&) = delete;

			const_reference operator[](size_type pos) const;

			const_reference at(size_type pos) const;
			const_reference front() const;
			const_reference back() const;
			const value_type *data() const noexcept;

			const_iterator begin() const noexcept;
			const_iterator cbegin() const noexcept;
			const_iterator end() const noexcept;
			const_iterator cend() const noexcept;

			const_reverse_iterator rbegin() const noexcept;
			const_reverse_iterator crbegin() const noexcept;
			const_reverse_iterator rend() const noexcept;
			const_reverse_iterator crend() const noexcept;

			bool empty() const noexcept;
			size_type size() const noexcept;

			size_type capacity() const noexcept;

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
	observable_sequence_container<Container>::observable_sequence_container()
	{
	}

	template <typename Container>
	observable_sequence_container<Container>::observable_sequence_container(observable_sequence_container &&obj) :
		mInternal(std::move(obj.mInternal)),
		mChanged(std::move(obj.mChanged))
	{
	}

	template <typename Container>
	observable_sequence_container<Container>::observable_sequence_container(const Container &container) :
		mInternal(container)
	{
	}

	template <typename Container>
	observable_sequence_container<Container>::observable_sequence_container(Container &&container) :
		mInternal(std::move(container))
	{
	}

	template <typename Container>
	observable_sequence_container<Container>::observable_sequence_container(std::initializer_list<value_type> ilist) :
		mInternal(ilist)
	{
	}

	template <typename Container>
	template <typename... Args>
	observable_sequence_container<Container>::observable_sequence_container(Args&&... args) :
		mInternal(std::forward<Args>(args)...)
	{
	}

	template <typename Container>
	typename observable_sequence_container<Container>::const_reference observable_sequence_container<Container>::operator[](size_type pos) const
	{
		return mInternal[pos];
	}

	template <typename Container>
	typename observable_sequence_container<Container>::const_reference observable_sequence_container<Container>::at(size_type pos) const
	{
		return mInternal.at(pos);
	}

	template <typename Container>
	typename observable_sequence_container<Container>::const_reference observable_sequence_container<Container>::front() const
	{
		return mInternal.front();
	}

	template <typename Container>
	typename observable_sequence_container<Container>::const_reference observable_sequence_container<Container>::back() const
	{
		return mInternal.back();
	}

	template <typename Container>
	const typename observable_sequence_container<Container>::value_type *observable_sequence_container<Container>::data() const noexcept
	{
		return mInternal.data();
	}

	template <typename Container>
	typename observable_sequence_container<Container>::const_iterator observable_sequence_container<Container>::begin() const noexcept
	{
		return mInternal.begin();
	}

	template <typename Container>
	typename observable_sequence_container<Container>::const_iterator observable_sequence_container<Container>::cbegin() const noexcept
	{
		return mInternal.cbegin();
	}

	template <typename Container>
	typename observable_sequence_container<Container>::const_iterator observable_sequence_container<Container>::end() const noexcept
	{
		return mInternal.end();
	}

	template <typename Container>
	typename observable_sequence_container<Container>::const_iterator observable_sequence_container<Container>::cend() const noexcept
	{
		return mInternal.cend();
	}

	template <typename Container>
	typename observable_sequence_container<Container>::const_reverse_iterator observable_sequence_container<Container>::rbegin() const noexcept
	{
		return mInternal.rbegin();
	}

	template <typename Container>
	typename observable_sequence_container<Container>::const_reverse_iterator observable_sequence_container<Container>::crbegin() const noexcept
	{
		return mInternal.crbegin();
	}

	template <typename Container>
	typename observable_sequence_container<Container>::const_reverse_iterator observable_sequence_container<Container>::rend() const noexcept
	{
		return mInternal.rend();
	}

	template <typename Container>
	typename observable_sequence_container<Container>::const_reverse_iterator observable_sequence_container<Container>::crend() const noexcept
	{
		return mInternal.crend();
	}

	template <typename Container>
	bool observable_sequence_container<Container>::empty() const noexcept
	{
		return mInternal.empty();
	}

	template <typename Container>
	typename observable_sequence_container<Container>::size_type observable_sequence_container<Container>::size() const noexcept
	{
		return mInternal.size();
	}

	template <typename Container>
	typename observable_sequence_container<Container>::size_type observable_sequence_container<Container>::capacity() const noexcept
	{
		return mInternal.capacity();
	}

	template <typename Container>
	template <typename F>
	boost::signals2::connection observable_sequence_container<Container>::connect_changed(F &&handler) const
	{
		return mChanged.connect(handler);
	}
}

#endif
