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

#ifndef Kros_Utils_Math_approximate_hpp
#define Kros_Utils_Math_approximate_hpp

#include <cmath>

#include "Functions.hpp"

namespace Kros::Utils::Math
{
	/*!
		\brief Represents an approximate scalar, with a mean and an error.

		\param T The element type.
	*/
	template <typename T>
	class approximate
	{
		public:
			using Delta = decltype(std::declval<T>() - std::declval<T>());
			using Product = decltype(std::declval<T>() * std::declval<T>());

			constexpr approximate(const T &mean, const Delta &error);

			/*!
				\brief Construct or implicitly cast from an exactValue.

				\param exactValue The value, which is assumed to be an exact measurement with no error.
			*/
			constexpr approximate(const T &exactValue);

			/*!
				\brief Explicit cast to exact value type.

				This is the same as mean.
			*/
			constexpr explicit operator T() const;

			/*!
				\brief Calculate the addition of this and rhs.

				This does not change the error.

				\param rhs An exact value.
			*/
			constexpr approximate<T> operator +(const T &rhs) const;

			/*!
				\brief Calculate the addition of this and rhs.
			*/
			constexpr approximate<T> operator +(const approximate<T> &rhs) const;

			/*!
				\brief Calculate the subtraction of this and rhs.

				This does not change the error.

				\param rhs An exact value.
			*/
			constexpr approximate<Delta> operator -(const T &rhs) const;

			/*!
				\brief Calculate the subtraction of this and rhs.
			*/
			constexpr approximate<Delta> operator -(const approximate<T> &rhs) const;

			template <typename S>
			constexpr approximate<T> operator *(const S &rhs) const;

			/*!
				\brief Calculate the product of lhs and this.

				This function is essentially the same as lhs*(*this), which will ideally have the same result as
				(*this)*lhs, but this is only guaranteed to be true for primitive integer type.
			*/
			template <typename S>
			constexpr approximate<T> right_hand_product(const S &lhs) const;

			/*!
				\brief Get the mean of this approximate value.
			*/
			constexpr T mean() const;

			/*!
				\brief Get the error (which is a standard deviation) of this approximate value.

				If the error is zero, then this is an exact value.
			*/
			constexpr Delta error() const;
		private:
			T mMean;
			Delta mError;
	};

	template <typename T, typename S>
	constexpr approximate<T> operator *(const S &lhs, const approximate<T> & rhs);

	template <typename T>
	constexpr approximate<T>::approximate(const T &mean, const Delta &error) :
		mMean(mean),
		mError(error)
	{
	}

	template <typename T>
	constexpr approximate<T>::approximate(const T &exactValue) :
		mMean(exactValue),
		mError(0)
	{
	}

	template <typename T>
	constexpr approximate<T>::operator T() const
	{
		return mean();
	}

	template <typename T>
	constexpr T approximate<T>::mean() const
	{
		return mMean;
	}

	template <typename T>
	constexpr typename approximate<T>::Delta approximate<T>::error() const
	{
		return mError;
	}

	template <typename T>
	constexpr approximate<T> approximate<T>::operator +(const T &rhs) const
	{
		return approximate<T>(mMean + rhs, mError);
	}

	template <typename T>
	constexpr approximate<typename approximate<T>::Delta> approximate<T>::operator -(const T &rhs) const
	{
		return approximate<Delta>(mMean - rhs, mError);
	}

	template <typename T>
	constexpr approximate<T> approximate<T>::operator +(const approximate<T> &rhs) const
	{
		using std::sqrt;

		return
			approximate<T>
			(
				mMean + rhs.mMean,
				sqrt
				(
					// σ_l^2 + σ_r^2 + 2σ_lr
					// where σ_lr = E[(L - μ_l)(R - μ_r)] = 0
					square(mError) + square(rhs.mError)
				)
			);
	}

	template <typename T>
	constexpr approximate<typename approximate<T>::Delta> approximate<T>::operator -(const approximate<T> &rhs) const
	{
		using std::sqrt;

		return
			approximate<T>
			(
				mMean - rhs.mMean,
				sqrt
				(
					// σ_l^2 + σ_r^2 - 2σ_lr
					// where σ_lr = E[(L - μ_l)(R - μ_r)] = 0
					square(mError) + square(rhs.mError)
				)
			);
	}

	template <typename T>
	template <typename S>
	constexpr approximate<T> approximate<T>::operator *(const S &rhs) const
	{
		return
			approximate<T>
			(
				mMean * rhs,
				mError * abs(rhs)
			);
	}

	template <typename T>
	template <typename S>
	constexpr approximate<T> approximate<T>::right_hand_product(const S &rhs) const
	{
		return
			approximate<T>
			(
				rhs * mMean,
				abs(rhs) * mError
			);
	}

	template <typename T, typename S>
	constexpr approximate<T> operator *(const S &lhs, const approximate<T> & rhs)
	{
		return rhs.right_hand_product(lhs);
	}
}

#endif
