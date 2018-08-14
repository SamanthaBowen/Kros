#ifndef Unicorn_Utils_Math_BoostExtension_qvm_units_hpp
#define Unicorn_Utils_Math_BoostExtension_qvm_units_hpp

// TODO: Document that is allows boost::qvm to work with boost::units::quantities.

#include <boost/qvm/deduce_scalar.hpp>
#include <boost/units/quantity.hpp>

#include "units.hpp"

namespace Unicorn::Utils::Math::detail
{
	template <template<typename> typename Op, size_t I, size_t L, typename V, typename U, typename O>
	void OperateRemaining(V &&v, U &&u, O &out)
	{
		if constexpr (L > 0)
		{
			boost::qvm::A<I>(out) = Op<void>()(boost::qvm::A<I>(v), u);
			OperateRemaining<Op, I + 1, L - 1>(v, std::forward<U>(u), out);
		}
	}

	template <template<typename> typename Op, typename V, typename UnitDim, typename UnitSystem>
	inline auto Operate(const V &v, const boost::units::unit<UnitDim, UnitSystem> &u) ->
		std::enable_if_t
		<
			boost::qvm::is_vec<V>::value,
			boost::qvm::vec
			<
				decltype(std::declval<typename boost::qvm::vec_traits<V>::scalar_type>() * u),
				boost::qvm::vec_traits<V>::dim
			>
		>
	{
		constexpr auto dim = boost::qvm::vec_traits<V>::dim;

		boost::qvm::vec
		<
			decltype(std::declval<typename boost::qvm::vec_traits<V>::scalar_type>() * u),
			boost::qvm::vec_traits<V>::dim
		>
		result;

		OperateRemaining<std::multiplies, 0, dim>(v, u, result);
		return result;
	}
}

namespace boost
{
	namespace qvm
	{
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
					throw std::logic_error("Zero is the only unit-less value that makes sense for boost::units::quantity.");
			}
		};

		template <typename VT, size_t VL, typename UnitDim, typename UnitSystem>
		inline auto operator *(const boost::qvm::vec<VT, VL> &v, const boost::units::unit<UnitDim, UnitSystem> &u)
		{
			return Unicorn::Utils::Math::detail::Operate<std::multiplies, 0, VL>(v, u);
		}

		template <typename VT, size_t VL, typename UnitDim, typename UnitSystem>
		inline auto operator /(const boost::qvm::vec<VT, VL> &v, const boost::units::unit<UnitDim, UnitSystem> &u)
		{
			return Unicorn::Utils::Math::detail::Operate<std::divides, 0, VL>(v, u);
		}

		template <typename VT, typename UnitDim, typename UnitSystem>
		inline auto operator *
		(
			const decltype(ZXY(std::declval<boost::qvm::vec<VT, 3>>())) &v,
			const boost::units::unit<UnitDim, UnitSystem> &u
		)
		{
			return Unicorn::Utils::Math::detail::Operate<std::multiplies, 0, 3>(v, u);
		}

		template <typename VT, typename UnitDim, typename UnitSystem>
		inline auto operator /
		(
			const decltype(ZXY(std::declval<boost::qvm::vec<VT, 3>>())) &v,
			const boost::units::unit<UnitDim, UnitSystem> &u
		)
		{
			return Unicorn::Utils::Math::detail::Operate<std::divides, 0, 3>(v, u);
		}
	}
}

#endif
