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

#ifndef Kros_Utils_Geometry_BoostExtension_qvm_units_hpp
#define Kros_Utils_Geometry_BoostExtension_qvm_units_hpp

// TODO: Document that is allows boost::qvm to work with boost::units::quantities.

#include <functional>
#include <stdexcept>

#include <boost/qvm/deduce_scalar.hpp>
#include <boost/qvm/vec.hpp>
#include <boost/qvm/vec_access.hpp>
#include <boost/units/quantity.hpp>

#include "units.hpp"

namespace Kros::Utils::Math::detail
{
	template <template<typename> typename Op, typename L, typename R>
	using ScalarResult =
		decltype
		(
			Op<void>()(std::declval<L>(), std::declval<R>())
		);

	static_assert
	(
		std::is_same_v
		<
			ScalarResult<std::divides, double, double>,
			ScalarResult<std::divides, double, double>
		>
	);

	template <template<typename> typename Op, typename V, typename S>
	using VectorResultVS =
		std::enable_if_t
		<
			boost::qvm::is_vec<V>::value,
			boost::qvm::vec
			<
				ScalarResult<Op, typename boost::qvm::vec_traits<V>::scalar_type, S>,
				boost::qvm::vec_traits<V>::dim
			>
		>;

	template <template<typename> typename Op, typename S, typename V>
	using VectorResultSV =
		std::enable_if_t
		<
			boost::qvm::is_vec<V>::value,
			boost::qvm::vec
			<
				ScalarResult<Op, S, typename boost::qvm::vec_traits<V>::scalar_type>,
				boost::qvm::vec_traits<V>::dim
			>
		>;

	template <template<typename> typename Op, size_t I, size_t L, typename V, typename S, typename O>
	void OperateRemainingVS(V &&v, S &&s, O &out)
	{
		if constexpr (L > 0)
		{
			boost::qvm::A<I>(out) = Op<void>()(boost::qvm::A<I>(v), s);
			OperateRemainingVS<Op, I + 1, L - 1>(std::forward<V>(v), std::forward<S>(s), out);
		}
	}

	template <template<typename> typename Op, size_t I, size_t L, typename S, typename V, typename O>
	void OperateRemainingSV(S &&s, V &&v, O &out)
	{
		if constexpr (L > 0)
		{
			boost::qvm::A<I>(out) = Op<void>()(s, boost::qvm::A<I>(v));
			OperateRemainingSV<Op, I + 1, L - 1>(std::forward<S>(s), std::forward<V>(v), out);
		}
	}

	template <template<typename> typename Op, typename V, typename S>
	inline auto OperateVS(const V &v, const S &s) ->
		VectorResultVS<Op, V, S>
	{
		constexpr auto dim = boost::qvm::vec_traits<V>::dim;

		VectorResultVS<Op, V, S> result;

		OperateRemainingVS<Op, 0, dim>(v, s, result);
		return result;
	}

	template <template<typename> typename Op, typename S, typename V>
	inline auto OperateSV(const S &s, const V &v) ->
		VectorResultSV<Op, S, V>
	{
		constexpr auto dim = boost::qvm::vec_traits<V>::dim;

		VectorResultSV<Op, S, V> result;

		OperateRemainingVS<Op, 0, dim>(v, s, result);
		return result;
	}
}

namespace boost
{
	namespace qvm
	{
		template <typename Unit, typename Y>
		struct is_scalar<boost::units::quantity<Unit, Y>> :
			public std::true_type
		{
		};

		template <typename Unit, typename Y>
		struct deduce_scalar<Y, boost::units::quantity<Unit, Y>>
		{
			using type = boost::units::quantity<Unit, Y>;
		};

		template <typename Unit, typename Y>
		struct deduce_scalar<boost::units::quantity<Unit, Y>, Y>
		{
			using type = boost::units::quantity<Unit, Y>;
		};

		template <typename Unit, typename Y>
		struct scalar_traits<boost::units::quantity<Unit, Y>>
		{
			static constexpr boost::units::quantity<Unit, Y> value(int v)
			{
				if (v == 0)
					return boost::units::quantity<Unit, Y>::from_value(v);
				else
				{
					if constexpr (std::is_same_v<typename Unit::dimension_type, boost::units::dimensionless_type>)
						return boost::units::quantity<Unit, Y>::from_value(v);
					else
						throw std::logic_error("Zero is the only unit-less value that makes sense for boost::units::quantity.");
				}
			}
		};

		template <typename VT, int VL, typename UnitDim, typename UnitSystem>
		inline auto operator *(const boost::qvm::vec<VT, VL> &v, const boost::units::unit<UnitDim, UnitSystem> &u)
		{
			return Kros::Utils::Math::detail::OperateVS<std::multiplies>(v, u);
		}

		template <typename VT, int VL, typename UnitDim, typename UnitSystem>
		inline auto operator /(const boost::qvm::vec<VT, VL> &v, const boost::units::unit<UnitDim, UnitSystem> &u)
		{
			return Kros::Utils::Math::detail::OperateVS<std::divides>(v, u);
		}

		template <typename VT, int VL, typename QuantityUnit, typename QuantityY>
		inline auto operator *(const boost::qvm::vec<VT, VL> &v, const boost::units::quantity<QuantityUnit, QuantityY> &q)
		{
			return Kros::Utils::Math::detail::OperateVS<std::multiplies>(v, q);
		}

		template <typename VT, int VL, typename QuantityUnit, typename QuantityY>
		inline auto operator /(const boost::qvm::vec<VT, VL> &v, const boost::units::quantity<QuantityUnit, QuantityY> &q)
		{
			return Kros::Utils::Math::detail::OperateVS<std::divides>(v, q);
		}

		template <typename VT, int VL, typename QuantityUnit, typename QuantityY>
		inline auto operator *
		(
			const boost::units::quantity<QuantityUnit, QuantityY> &q,
			const boost::qvm::vec<VT, VL> &v
		)
		{
			return Kros::Utils::Math::detail::OperateSV<std::multiplies>(q, v);
		}

		template <typename VT, int VL, typename QuantityUnit, typename QuantityY>
		inline auto operator /
		(
			const boost::units::quantity<QuantityUnit, QuantityY> &q,
			const boost::qvm::vec<VT, VL> &v
		)
		{
			return Kros::Utils::Math::detail::OperateSV<std::divides>(q, v);
		}

		/*
		template <typename VT, typename UnitDim, typename UnitSystem>
		inline auto operator *
		(
			const decltype(ZXY(std::declval<boost::qvm::vec<VT, 3>>())) &v,
			const boost::units::unit<UnitDim, UnitSystem> &u
		)
		{
			return Kros::Utils::Math::detail::Operate<std::multiplies>(v, u);
		}

		template <typename VT, typename UnitDim, typename UnitSystem>
		inline auto operator /
		(
			const decltype(ZXY(std::declval<boost::qvm::vec<VT, 3>>())) &v,
			const boost::units::unit<UnitDim, UnitSystem> &u
		)
		{
			return Kros::Utils::Math::detail::Operate<std::divides>(v, u);
		}
		*/

		// TODO: Generalized Length
		template <typename QuantityUnit, typename QuantityY>
		inline auto mag
		(
			const boost::qvm::vec<boost::units::quantity<QuantityUnit, QuantityY>, 2> &v
		)
		{
			return
				boost::units::quantity<QuantityUnit, QuantityY>::from_value
				(
					sqrt
					(
						X(v).value()*X(v).value() +
						Y(v).value()*Y(v).value()
					)
				);
		}

		template <typename QuantityUnit, typename QuantityY>
		inline auto mag
		(
			const boost::qvm::vec<boost::units::quantity<QuantityUnit, QuantityY>, 3> &v
		)
		{
			return
				boost::units::quantity<QuantityUnit, QuantityY>::from_value
				(
					sqrt
					(
						X(v).value()*X(v).value() +
						Y(v).value()*Y(v).value() +
						Z(v).value()*Z(v).value()
					)
				);
		}

		template <typename QuantityUnit, typename QuantityY>
		inline auto normalized
		(
			const boost::qvm::vec<boost::units::quantity<QuantityUnit, QuantityY>, 3> &v
		)
		{
			return
				normalized
				(
					boost::qvm::vec<QuantityY, 3>
					{
						X(v).value(),
						Y(v).value(),
						Z(v).value()
					}
				);
		}
	}
}

#endif
