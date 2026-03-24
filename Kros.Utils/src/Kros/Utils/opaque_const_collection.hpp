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

#ifndef Kros_Utils_opaque_const_collection_hpp
#define Kros_Utils_opaque_const_collection_hpp

#include <utility>

#include "Kros/Utils/Pointers/fake_ptr.hpp"

namespace Kros::Utils
{
	namespace detail
	{
		template <typename T>
		class opaque_const_collection_iterator_impl;

		template <typename T>
		class opaque_const_collection_impl;
	}

	/*!
		\brief A read-only view of a collection of unspecified type.

		\tparam T The element type.
	*/
	template <typename T>
	class opaque_const_collection
	{
		public:
			class iterator
			{
				friend class Utils::opaque_const_collection<T>;

				public:
					constexpr iterator();
					iterator(const iterator &other);
					iterator(iterator &&other);

					bool operator ==(const iterator &other) const;
					bool operator !=(const iterator &other) const;

					const T operator *() const;
					fake_ptr<const T> operator ->() const;

					iterator &operator++();
					iterator operator++(int);
				private:
					std::unique_ptr<detail::opaque_const_collection_iterator_impl<T>> mImpl;

					iterator(detail::opaque_const_collection_iterator_impl<T> *impl);
			};

			using const_iterator = iterator;

			// TODO: Accept pointers and smart pointers too? Maybe we can use deref.
			template <typename Impl>
			opaque_const_collection(Impl &&impl);

			size_t size() const;
			const_iterator begin() const;
			const_iterator cbegin() const;
			const_iterator end() const;
			const_iterator cend() const;
		private:
			std::unique_ptr<detail::opaque_const_collection_impl<T>> mImpl;
	};

	namespace detail
	{
		template <typename T>
		class opaque_const_collection_iterator_impl
		{
			public:
				virtual ~opaque_const_collection_iterator_impl() = default;

				virtual bool equals(const opaque_const_collection_iterator_impl<T> &other) const = 0;

				virtual opaque_const_collection_iterator_impl<T> *clone() = 0;
				virtual fake_ptr<const T> get() const = 0;
				virtual void increment() = 0;
		};

		template <typename Impl, typename T>
		class opaque_const_collection_impl_te;

		template <typename Impl, typename T>
		class opaque_const_collection_iterator_impl_te :
			public opaque_const_collection_iterator_impl<T>
		{
			template <typename I, typename U>
			friend class detail::opaque_const_collection_impl_te;

			private:
				Impl mImpl;

				opaque_const_collection_iterator_impl_te(Impl impl) :
					mImpl(impl)
				{
				}
			public:
				virtual ~opaque_const_collection_iterator_impl_te() = default;

				virtual bool equals(const opaque_const_collection_iterator_impl<T> &other) const override
				{
					if (const auto otherTe = dynamic_cast<const opaque_const_collection_iterator_impl_te<Impl, T> *>(&other))
						return mImpl == otherTe->mImpl;
					else
						return false;
				}

				virtual opaque_const_collection_iterator_impl<T> *clone() override
				{
					return new opaque_const_collection_iterator_impl_te<Impl, T>(mImpl);
				}

				virtual fake_ptr<const T> get() const override { return fake_ptr<const T>(*mImpl); }
				virtual void increment() override { ++mImpl; }
		};

		template <typename T>
		class opaque_const_collection_impl
		{
			public:
				virtual ~opaque_const_collection_impl() = default;

				virtual size_t size() const = 0;
				virtual opaque_const_collection_iterator_impl<T> *cbegin() const = 0;
				virtual opaque_const_collection_iterator_impl<T> *cend() const = 0;
		};

		template <typename Impl, typename T>
		class opaque_const_collection_impl_te :
			public opaque_const_collection_impl<T>
		{
			friend class Utils::opaque_const_collection<T>;

			private:
				Impl mImpl;

				opaque_const_collection_impl_te(Impl &&impl) :
					mImpl(std::forward<Impl>(impl))
				{
				}
			public:
				virtual ~opaque_const_collection_impl_te() = default;

				virtual size_t size() const override { return mImpl.size(); }

				virtual opaque_const_collection_iterator_impl<T> *cbegin() const override
				{
					return new opaque_const_collection_iterator_impl_te<decltype(std::cbegin(mImpl)), T>(std::cbegin(mImpl));
				}

				virtual opaque_const_collection_iterator_impl<T> *cend() const override
				{
					return new opaque_const_collection_iterator_impl_te<decltype(std::cend(mImpl)), T>(std::cend(mImpl));
				}
		};
	}

	template <typename T>
	inline constexpr opaque_const_collection<T>::iterator::iterator()
	{
	}

	template <typename T>
	inline opaque_const_collection<T>::iterator::iterator(const iterator &other) :
		mImpl(other->mImpl->clone())
	{
	}

	template <typename T>
	inline opaque_const_collection<T>::iterator::iterator(iterator &&other) :
		mImpl(std::exchange(other->mImpl, nullptr))
	{
	}

	template <typename T>
	inline opaque_const_collection<T>::iterator::iterator(detail::opaque_const_collection_iterator_impl<T> *impl) :
		mImpl(impl)
	{
	}

	template <typename T>
	inline bool opaque_const_collection<T>::iterator::operator ==(const opaque_const_collection<T>::iterator &other) const
	{
		if (mImpl)
		{
			if (other.mImpl)
				mImpl->equals(*other.mImpl);
			else
				return false;
		}
		else
			return other.mImpl == nullptr;
	}

	template <typename T>
	inline bool opaque_const_collection<T>::iterator::operator !=(const opaque_const_collection<T>::iterator &other) const
	{
		if (mImpl)
		{
			if (other.mImpl)
				return !mImpl->equals(*other.mImpl);
			else
				return true;
		}
		else
			return other.mImpl != nullptr;
	}

	template <typename T>
	inline const T opaque_const_collection<T>::iterator::operator *() const
	{
		return *(mImpl->get());
	}

	template <typename T>
	inline fake_ptr<const T> opaque_const_collection<T>::iterator::operator ->() const
	{
		return mImpl->get();
	}

	template <typename T>
	inline typename opaque_const_collection<T>::iterator &opaque_const_collection<T>::iterator::operator++()
	{
		mImpl->increment();
		return *this;
	}

	template <typename T>
	inline typename opaque_const_collection<T>::iterator opaque_const_collection<T>::iterator::operator++(int)
	{
		iterator old = *this;
		mImpl->increment();
		return old;
	}

	template <typename T>
	template <typename Impl>
	inline opaque_const_collection<T>::opaque_const_collection(Impl &&impl) :
		mImpl(new detail::opaque_const_collection_impl_te<Impl, T>(std::forward<Impl>(impl)))
	{
	}

	template <typename T>
	inline size_t opaque_const_collection<T>::size() const
	{
		return mImpl->size();
	}

	template <typename T>
	inline typename opaque_const_collection<T>::const_iterator opaque_const_collection<T>::begin() const
	{
		return cbegin();
	}

	template <typename T>
	inline typename opaque_const_collection<T>::const_iterator opaque_const_collection<T>::cbegin() const
	{
		return opaque_const_collection<T>::const_iterator(mImpl->cbegin());
	}

	template <typename T>
	inline typename opaque_const_collection<T>::const_iterator opaque_const_collection<T>::end() const
	{
		return cend();
	}

	template <typename T>
	inline typename opaque_const_collection<T>::const_iterator opaque_const_collection<T>::cend() const
	{
		return opaque_const_collection<T>::const_iterator(mImpl->cend());
	}
}

#endif
