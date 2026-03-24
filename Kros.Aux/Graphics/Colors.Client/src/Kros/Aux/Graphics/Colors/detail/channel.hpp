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

#ifndef Kros_Aux_Graphics_Colors_detail_channel_hpp
#define Kros_Aux_Graphics_Colors_detail_channel_hpp

#include <type_traits>
#include <limits>

#include "channel_traits.hpp"

namespace Kros
{
namespace Aux
{
namespace Graphics
{
namespace Colors
{
namespace detail
{
	template <typename T>
	class channel
	{
		public:
			constexpr channel(const channel &obj);
			constexpr channel(T &reference);

			constexpr operator T&();

			template <typename U>
			channel &operator =(channel<U> rhs);
		private:
			T &mReference;
	};

	template <typename T>
	constexpr channel<T>::channel(const channel<T> &obj) :
		mReference(obj.mReference)
	{
	}

	template <typename T>
	constexpr channel<T>::channel(T &reference) :
		mReference(reference)
	{
	}

	template <typename T>
	constexpr channel<T>::operator T&()
	{
		return mReference;
	}

	template <typename T>
	template <typename U>
	channel<T> &channel<T>::operator =(channel<U> rhs)
	{
		mReference = channel_traits<T>::template from<U>(rhs);
		return *this;
	}

	template <>
	class channel<one>
	{
		public:
			constexpr channel(const channel &obj);
			constexpr channel(one reference);

			constexpr operator one();

			template <typename U>
			channel &operator =(channel<U> rhs);
		private:
			one mReference;
	};

	constexpr channel<one>::channel(const channel<one> &obj) :
		mReference(obj.mReference)
	{
	}

	constexpr channel<one>::channel(one reference) :
		mReference(reference)
	{
	}

	constexpr channel<one>::operator one()
	{
		return mReference;
	}

	template <typename U>
	channel<one> &channel<one>::operator =(channel<U> rhs)
	{
		//mReference = channel_traits<one>::template from<U>(rhs);
		return *this;
	}

	template <>
	class channel<const one>
	{
		public:
			constexpr channel(const channel &obj);
			constexpr channel(one reference);

			constexpr operator one();
		private:
			one mReference;
	};

	constexpr channel<const one>::channel(const channel<const one> &obj) :
		mReference(obj.mReference)
	{
	}

	constexpr channel<const one>::channel(one reference) :
		mReference(reference)
	{
	}

	constexpr channel<const one>::operator one()
	{
		return mReference;
	}
}
}
}
}
}

#endif
