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

#ifndef Kros_Utils_Geometry_BoxEdges2d_hpp
#define Kros_Utils_Geometry_BoxEdges2d_hpp

#include <boost/qvm/vec.hpp>
#include "Kros/Utils/Hash/hash.hpp"

namespace Kros::Utils
{
	template <typename T>
	struct BoxEdges2d
	{
		using difference_type = decltype(std::declval<T>() - std::declval<T>());

		T Left;
		T Right;
		T Bottom;
		T Top;

		constexpr BoxEdges2d();

		constexpr BoxEdges2d
		(
			T left, T right,
			T bottom, T top
		);

		template <typename U>
		constexpr BoxEdges2d(const BoxEdges2d<U> &other);

		constexpr bool operator ==(const BoxEdges2d<T> &rhs) const;
		constexpr bool operator !=(const BoxEdges2d<T> &rhs) const;
		constexpr BoxEdges2d<T> operator &(const BoxEdges2d<T> &rhs) const;
		constexpr BoxEdges2d<T> &operator +=(const BoxEdges2d<T> &rhs);
		constexpr BoxEdges2d<T> operator +(const BoxEdges2d<T> &rhs) const;

		template <typename U>
		constexpr BoxEdges2d<T> operator *(U rhs) const;

		template <typename U>
		BoxEdges2d<T> operator *(boost::qvm::vec<U, 2> rhs) const;

		template <typename U>
		constexpr BoxEdges2d<T> operator /(U rhs) const;

		boost::qvm::vec<difference_type, 2> GetSize() const;
	};

	template <typename T>
	inline constexpr BoxEdges2d<T>::BoxEdges2d()
	{
	}

	template <typename T>
	inline constexpr BoxEdges2d<T>::BoxEdges2d
	(
		T left, T right,
		T bottom, T top
	) :
		Left(left), Right(right),
		Bottom(bottom), Top(top)
	{
	}

	template <typename T>
	template <typename U>
	inline constexpr BoxEdges2d<T>::BoxEdges2d(const BoxEdges2d<U>& other) :
		Left(other.Left), Right(other.Right),
		Bottom(other.Bottom), Top(other.Top)
	{
	}

	template <typename T>
	inline constexpr bool BoxEdges2d<T>::operator ==(const BoxEdges2d<T> &rhs) const
	{
		return
			Left == rhs.Left and
			Right == rhs.Right and
			Bottom == rhs.Bottom and
			Top == rhs.Top;
	}

	template <typename T>
	inline constexpr bool BoxEdges2d<T>::operator !=(const BoxEdges2d<T> &rhs) const
	{
		return !(*this == rhs);
	}

	template <typename T>
	inline constexpr BoxEdges2d<T> BoxEdges2d<T>::operator &(const BoxEdges2d<T> &rhs) const
	{
		return
			{
				Left & rhs.Left,
				Right & rhs.Right,
				Bottom & rhs.Bottom,
				Top & rhs.Top
			};
	}

	template <typename T>
	inline constexpr BoxEdges2d<T> &BoxEdges2d<T>::operator +=(const BoxEdges2d<T> &rhs)
	{
		Left += rhs.Left;
		Right += rhs.Right;
		Bottom += rhs.Bottom;
		Top += rhs.Top;
		
		return *this;
	}

	template <typename T>
	inline constexpr BoxEdges2d<T> BoxEdges2d<T>::operator +(const BoxEdges2d<T> &rhs) const
	{
		return
			{
				Left + rhs.Left,
				Right + rhs.Right,
				Bottom + rhs.Bottom,
				Top + rhs.Top
			};
	}

	template <typename T>
	template <typename U>
	inline constexpr BoxEdges2d<T> BoxEdges2d<T>::operator *(U rhs) const
	{
		return
			{
				Left * rhs,
				Right * rhs,
				Bottom * rhs,
				Top * rhs
			};
	}

	template <typename T>
	template <typename U>
	inline BoxEdges2d<T> BoxEdges2d<T>::operator *(boost::qvm::vec<U, 2> rhs) const
	{
		return
			{
				Left * X(rhs),
				Right * X(rhs),
				Bottom * Y(rhs),
				Top * Y(rhs)
			};
	}

	template <typename T>
	template <typename U>
	inline constexpr BoxEdges2d<T> BoxEdges2d<T>::operator /(U rhs) const
	{
		return
			{
				Left / rhs,
				Right / rhs,
				Bottom / rhs,
				Top / rhs
			};
	}

	template <typename T>
	boost::qvm::vec<typename BoxEdges2d<T>::difference_type, 2> BoxEdges2d<T>::GetSize() const
	{
		return
			{
				Right - Left,
				Top - Bottom
			};
	}
}

namespace std
{
	template <typename T>
	struct hash<Kros::Utils::BoxEdges2d<T>>
	{
		inline constexpr size_t operator ()(const Kros::Utils::BoxEdges2d<T> &obj)
		{
			return
				Kros::Utils::combined_hash
				(
					obj.Left, obj.Right,
					obj.Bottom, obj.Top,
					obj.Back, obj.Front
				);
		}
	};
}

#endif
