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

#ifndef Kros_Utils_Geometry_BoxFaces3d_hpp
#define Kros_Utils_Geometry_BoxFaces3d_hpp

#include "Kros/Utils/Hash/hash.hpp"

namespace Kros::Utils
{
	template <typename T>
	struct BoxFaces3d
	{
		T Left;
		T Right;
		T Bottom;
		T Top;
		T Back;
		T Front;

		constexpr BoxFaces3d();

		constexpr BoxFaces3d
		(
			T left, T right,
			T bottom, T top,
			T back, T front
		);

		template <typename U>
		constexpr BoxFaces3d(const BoxFaces3d<U> &other);

		constexpr bool operator ==(const BoxFaces3d<T> &rhs) const;
		constexpr bool operator !=(const BoxFaces3d<T> &rhs) const;
		constexpr BoxFaces3d<T> operator &(const BoxFaces3d<T> &rhs) const;
		constexpr BoxFaces3d<T> &operator +=(const BoxFaces3d<T> &rhs);
		constexpr BoxFaces3d<T> operator +(const BoxFaces3d<T> &rhs) const;

		template <typename U>
		constexpr BoxFaces3d<T> operator *(U rhs) const;

		template <typename U>
		constexpr BoxFaces3d<T> operator /(U rhs) const;
	};

	template <typename T>
	inline constexpr BoxFaces3d<T>::BoxFaces3d()
	{
	}

	template <typename T>
	inline constexpr BoxFaces3d<T>::BoxFaces3d
	(
		T left, T right,
		T bottom, T top,
		T back, T front
	) :
		Left(left), Right(right),
		Bottom(bottom), Top(top),
		Back(back), Front(front)
	{
	}

	template <typename T>
	template <typename U>
	inline constexpr BoxFaces3d<T>::BoxFaces3d(const BoxFaces3d<U> &other) :
		Left(other.Left), Right(other.Right),
		Bottom(other.Bottom), Top(other.Top),
		Back(other.Back), Front(other.Front)
	{
	}

	template <typename T>
	inline constexpr bool BoxFaces3d<T>::operator ==(const BoxFaces3d<T> &rhs) const
	{
		return
			Left == rhs.Left and
			Right == rhs.Right and
			Bottom == rhs.Bottom and
			Top == rhs.Top and
			Back == rhs.Back and
			Front == rhs.Front;
	}

	template <typename T>
	inline constexpr bool BoxFaces3d<T>::operator !=(const BoxFaces3d<T> &rhs) const
	{
		return !(*this == rhs);
	}

	template <typename T>
	constexpr BoxFaces3d<T> BoxFaces3d<T>::operator &(const BoxFaces3d<T> &rhs) const
	{
		return
			{
				Left & rhs.Left,
				Right & rhs.Right,
				Bottom & rhs.Bottom,
				Top & rhs.Top,
				Back & rhs.Back,
				Front & rhs.Front,
			};
	}

	template <typename T>
	constexpr BoxFaces3d<T> &BoxFaces3d<T>::operator +=(const BoxFaces3d<T> &rhs)
	{
		Left += rhs.Left;
		Right += rhs.Right;
		Bottom += rhs.Bottom;
		Top += rhs.Top;
		Front += rhs.Front;
		Back += rhs.Back;
		
		return *this;
	}

	template <typename T>
	constexpr BoxFaces3d<T> BoxFaces3d<T>::operator +(const BoxFaces3d<T> &rhs) const
	{
		return
			{
				Left + rhs.Left,
				Right + rhs.Right,
				Bottom + rhs.Bottom,
				Top + rhs.Top,
				Back + rhs.Back,
				Front + rhs.Front
			};
	}

	template <typename T>
	template <typename U>
	constexpr BoxFaces3d<T> BoxFaces3d<T>::operator *(U rhs) const
	{
		return
			{
				Left * rhs,
				Right * rhs,
				Bottom * rhs,
				Top * rhs,
				Back * rhs,
				Front * rhs
			};
	}

	template <typename T>
	template <typename U>
	constexpr BoxFaces3d<T> BoxFaces3d<T>::operator /(U rhs) const
	{
		return
			{
				Left / rhs,
				Right / rhs,
				Bottom / rhs,
				Top / rhs,
				Back / rhs,
				Front / rhs
			};
	}
}

namespace std
{
	template <typename T>
	struct hash<Kros::Utils::BoxFaces3d<T>>
	{
		inline constexpr size_t operator ()(const Kros::Utils::BoxFaces3d<T> &obj)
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
