#ifndef Unicorn_Utils_Math_BoostExtension_qvm_units_hpp
#define Unicorn_Utils_Math_BoostExtension_qvm_units_hpp

// TODO: Document that is allows boost::qvm to work with boost::units::quantities.

#include <boost/qvm/deduce_scalar.hpp>
#include <boost/units/quantity.hpp>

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
	}

	namespace units
	{
		// HACK: hacky
		template <typename Unit, typename Y>
		constexpr auto operator *(int s, const boost::units::quantity<Unit, Y> &q)
		{
			return Y(s) * q;
		}
	}
}

#endif
