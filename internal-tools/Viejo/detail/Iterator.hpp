/*
	Viejo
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

#ifndef Viejo_Iterator_hpp
#define Viejo_Iterator_hpp

namespace Mono
{
	namespace detail
	{
		template
		<
			typename Container,
			typename Element,
			typename Element::InternalType* (*GetNext)(typename Container::InternalType* container, void** iter)
		>
		class Iterator
		{
			public:
				static Iterator begin(typename Container::InternalType* container);
				static Iterator end(typename Container::InternalType* container);
				
				bool operator ==(const Iterator& rhs) const;
				bool operator !=(const Iterator& rhs) const;
				
				Element operator *() const;
				Iterator& operator ++();
			private:
				typename Container::InternalType* mContainer;
				typename Element::InternalType* mElement;
				void* mIter;
				
				Iterator() = default;
				Iterator(typename Container::InternalType* container);
		};
		
		template
		<
			typename Container,
			typename Element,
			auto GetCount,
			auto GetNext
		>
		class Iterable;
		
		template
		<
			typename Container, typename ContainerInternal,
			typename Element, typename ElementInternal,
			int (*GetCount)(ContainerInternal* container),
			ElementInternal* (*GetNext)(ContainerInternal* container, void** iter)
		>
		class Iterable<Container, Element, GetCount, GetNext>
		{
			public:
				using iterator =
					detail::Iterator
					<
						Container,
						Element,
						GetNext
					>;
				
				explicit Iterable(const Container& container);
				
				size_t size() const;
				iterator begin() const;
				iterator end() const;
			private:
				ContainerInternal* mContainer;
		};
		
		template
		<
			typename Container,
			typename Element,
			typename Element::InternalType* (*GetNext)(typename Container::InternalType* container, void** iter)
		>
		inline Iterator<Container, Element, GetNext> Iterator<Container, Element, GetNext>::begin(typename Container::InternalType* container)
		{
			return ++Iterator(container);
		}
		
		template
		<
			typename Container,
			typename Element,
			typename Element::InternalType* (*GetNext)(typename Container::InternalType* container, void** iter)
		>
		Iterator<Container, Element, GetNext> Iterator<Container, Element, GetNext>::end(typename Container::InternalType* container)
		{
			return Iterator(container);
		}
		
		template
		<
			typename Container,
			typename Element,
			typename Element::InternalType* (*GetNext)(typename Container::InternalType* container, void** iter)
		>
		inline Iterator<Container, Element, GetNext>::Iterator(typename Container::InternalType* container) :
			mContainer(container),
			mElement(nullptr),
			mIter(0)
		{
		}
		
		template
		<
			typename Container,
			typename Element,
			typename Element::InternalType* (*GetNext)(typename Container::InternalType* container, void** iter)
		>
		inline bool Iterator<Container, Element, GetNext>::operator ==(const Iterator& rhs) const
		{
			return
				(mContainer == rhs.mContainer) and
				(mElement == rhs.mElement) and
				(mIter == rhs.mIter);
		}
		
		template
		<
			typename Container,
			typename Element,
			typename Element::InternalType* (*GetNext)(typename Container::InternalType* container, void** iter)
		>
		inline bool Iterator<Container, Element, GetNext>::operator !=(const Iterator& rhs) const
		{
			return !(*this == rhs);
		}
		
		template
		<
			typename Container,
			typename Element,
			typename Element::InternalType* (*GetNext)(typename Container::InternalType* container, void** iter)
		>
		inline Element Iterator<Container, Element, GetNext>::operator *() const
		{
			return mElement;
		}
		
		template
		<
			typename Container,
			typename Element,
			typename Element::InternalType* (*GetNext)(typename Container::InternalType* container, void** iter)
		>
		inline Iterator<Container, Element, GetNext>& Iterator<Container, Element, GetNext>::operator ++()
		{
			mElement = GetNext(mContainer, &mIter);
			
			if (!mElement)
			{
				// So that this will be equal to `end`.
				mIter = 0;
			}
			
			return *this;
		}
		
		template
		<
			typename Container, typename ContainerInternal,
			typename Element, typename ElementInternal,
			int (*GetCount)(ContainerInternal* container),
			ElementInternal* (*GetNext)(ContainerInternal* container, void** iter)
		>
		inline Iterable<Container, Element, GetCount, GetNext>::Iterable(const Container& container) :
			mContainer(container.GetInternal())
		{
		}
		
		template
		<
			typename Container, typename ContainerInternal,
			typename Element, typename ElementInternal,
			int (*GetCount)(ContainerInternal* container),
			ElementInternal* (*GetNext)(ContainerInternal* container, void** iter)
		>
		inline size_t Iterable<Container, Element, GetCount, GetNext>::size() const
		{
			return GetCount(mContainer);
		}
		
		template
		<
			typename Container, typename ContainerInternal,
			typename Element, typename ElementInternal,
			int (*GetCount)(ContainerInternal* container),
			ElementInternal* (*GetNext)(ContainerInternal* container, void** iter)
		>
		inline Iterator<Container, Element, GetNext> Iterable<Container, Element, GetCount, GetNext>::begin() const
		{
			return iterator::begin(mContainer);
		}
		
		template
		<
			typename Container, typename ContainerInternal,
			typename Element, typename ElementInternal,
			int (*GetCount)(ContainerInternal* container),
			ElementInternal* (*GetNext)(ContainerInternal* container, void** iter)
		>
		inline Iterator<Container, Element, GetNext> Iterable<Container, Element, GetCount, GetNext>::end() const
		{
			return iterator::end(mContainer);
		}
	}
}

#endif
