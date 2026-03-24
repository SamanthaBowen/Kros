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

#ifndef Kros_Utils_Math_BoostExtension_approximate_vec_double_hpp
#define Kros_Utils_Math_BoostExtension_approximate_vec_double_hpp

#include <boost/qvm/mat.hpp>
#include <boost/qvm/mat_operations.hpp>
#include <boost/qvm/vec.hpp>

#include "../approximate.hpp"

namespace Kros::Utils::Math
{
	template <auto D>
	class approximate<boost::qvm::vec<double, D>>
	{
		public:
			using Value = boost::qvm::vec<double, D>;
			using Variance = boost::qvm::mat<double, D, D>;

			constexpr approximate(const Value &mean, const Variance &varianceMatrix);
			constexpr approximate(const Value &exactValue);

			constexpr explicit operator Value() const;

			constexpr const Value &mean() const;

			// TODO: Document that this is also called the Covariance Matrix.
			constexpr const Variance &variance() const;
		private:
			Value mMean;
			Variance mVariance;
	};

	template <auto D>
	inline constexpr approximate<boost::qvm::vec<double, D>>::approximate(const Value &mean, const Variance &varianceMatrix) :
		mMean(mean),
		mVariance(varianceMatrix)
	{
	}

	template <auto D>
	inline constexpr approximate<boost::qvm::vec<double, D>>::approximate(const Value &exactValue) :
		mMean(exactValue),
		mVariance(boost::qvm::zero_mat<double, D, D>())
	{
	}

	template <auto D>
	inline constexpr approximate<boost::qvm::vec<double, D>>::operator boost::qvm::vec<double, D>() const
	{
		return mean();
	}

	template <auto D>
	inline constexpr const boost::qvm::vec<double, D> &approximate<boost::qvm::vec<double, D>>::mean() const
	{
		return mMean;
	}

	template <auto D>
	inline constexpr const boost::qvm::mat<double, D, D> &approximate<boost::qvm::vec<double, D>>::variance() const
	{
		return mVariance;
	}
}

#endif
