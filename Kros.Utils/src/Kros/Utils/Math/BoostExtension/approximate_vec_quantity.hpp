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

#ifndef Kros_Utils_Math_BoostExtension_approximate_vec_quantity_hpp
#define Kros_Utils_Math_BoostExtension_approximate_vec_quantity_hpp

#include <boost/qvm/mat.hpp>
#include <boost/qvm/vec.hpp>
#include <boost/units/quantity.hpp>

#include "../approximate.hpp"

namespace Kros::Utils::Math
{
	template <auto D, typename Unit>
	class approximate<boost::qvm::vec<boost::units::quantity<Unit, double>, D>>
	{
		public:
			using Quantity = boost::units::quantity<Unit, double>;
			using QuantitySq = decltype(std::declval<Quantity>()*std::declval<Quantity>());
			using Value = boost::qvm::vec<Quantity, D>;
			using Variance = boost::qvm::mat<QuantitySq, D, D>;

			constexpr approximate(const Value &mean, const Variance &varianceMatrix);
			constexpr approximate(const Value &exactValue);

			constexpr explicit operator Value() const;

			const Value &mean() const;

			// TODO: Document that this is also called the Covariance Matrix.
			const Variance &variance() const;
		private:
			Value mMean;
			Variance mVariance;
	};

	template <auto D, typename Unit>
	inline constexpr approximate<boost::qvm::vec<boost::units::quantity<Unit, double>, D>>::approximate(const Value &mean, const Variance &varianceMatrix) :
		mMean(mean),
		mVariance(varianceMatrix)
	{
	}

	template <auto D, typename Unit>
	inline constexpr approximate<boost::qvm::vec<boost::units::quantity<Unit, double>, D>>::approximate(const Value &exactValue) :
		mMean(exactValue),
		mVariance(boost::qvm::zero_mat<QuantitySq, D, D>())
	{
	}

	template <auto D, typename Unit>
	inline constexpr approximate<boost::qvm::vec<boost::units::quantity<Unit, double>, D>>::operator Value() const
	{
		return mean();
	}

	template <auto D, typename Unit>
	inline
	const boost::qvm::vec<boost::units::quantity<Unit, double>, D> &
	approximate<boost::qvm::vec<boost::units::quantity<Unit, double>, D>>::mean() const
	{
		return mMean;
	}

	template <auto D, typename Unit>
	inline
	const typename approximate<boost::qvm::vec<boost::units::quantity<Unit, double>, D>>::Variance &
	approximate<boost::qvm::vec<boost::units::quantity<Unit, double>, D>>::variance() const
	{
		return mVariance;
	}
}

#endif
