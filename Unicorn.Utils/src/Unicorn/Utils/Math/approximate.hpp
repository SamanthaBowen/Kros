#ifndef Unicorn_Utils_Math_approximate_hpp
#define Unicorn_Utils_Math_approximate_hpp

#include <cmath>

#include "Functions.hpp"

namespace Unicorn
{
namespace Utils
{
namespace Math
{
	template <typename T>
	class approximate
	{
		public:
			using Delta = decltype(std::declval<T>() - std::declval<T>());
			using Product = decltype(std::declval<T>() * std::declval<T>());

			constexpr approximate(const T &mean, const Delta &error);
			constexpr approximate(const T &exactValue);

			constexpr explicit operator T() const;

			constexpr approximate<T> operator +(const T &rhs) const;
			constexpr approximate<T> operator +(const approximate<T> &rhs) const;
			constexpr approximate<Delta> operator -(const T &rhs) const;
			constexpr approximate<Delta> operator -(const approximate<T> &rhs) const;

			template <typename S>
			constexpr approximate<T> operator *(const S &rhs) const;

			template <typename S>
			constexpr approximate<T> right_hand_product(const S &lhs) const;

			constexpr T mean() const;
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
}
}

#endif
