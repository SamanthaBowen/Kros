#ifndef Unicorn_Xr_Styling_BoxThickness_hpp
#define Unicorn_Xr_Styling_BoxThickness_hpp

#include <utility>
#include <boost/qvm/vec.hpp>
#include <boost/qvm/vec_access.hpp>
#include <Unicorn/Utils/Hash/hash.hpp>

#include "Unicorn/Xr/Geometry/Quantities.hpp"

namespace Unicorn::Xr::Styling
{
	/*!
		\brief Describes a thickness length for each side of a 3D box.

		Similar to Geometry::BoxThickness, but more feature-complete.
	*/
	struct BoxThickness
	{
		using Length = Geometry::Length;
		
		boost::qvm::vec<std::pair<Length, Length>, 3> Values;

		BoxThickness();
		BoxThickness(const boost::qvm::vec<std::pair<Length, Length>, 3> &values);
		BoxThickness(Length value);
		BoxThickness(std::pair<Length, Length> xValues, std::pair<Length, Length> yValues, std::pair<Length, Length> zValues);
		BoxThickness(Length xNegative, Length xPositive, Length yNegative, Length yPosition, Length zNegative, Length zPosition);

		bool operator ==(const BoxThickness &rhs) const;
		bool operator !=(const BoxThickness &rhs) const;
		BoxThickness &operator +=(const BoxThickness &rhs);
		BoxThickness operator +(const BoxThickness &rhs) const;

		size_t hash_code() const;

		boost::qvm::vec<Length, 3> GetCenterDelta() const;
		boost::qvm::vec<Length, 3> GetSizeDelta() const;
	};

	inline BoxThickness::BoxThickness() :
		BoxThickness
		(
			boost::qvm::vec<std::pair<Length, Length>, 3>
			{
				std::pair<Length, Length> { Length::from_value(0), Length::from_value(0) },
				std::pair<Length, Length> { Length::from_value(0), Length::from_value(0) },
				std::pair<Length, Length> { Length::from_value(0), Length::from_value(0) }
			}
		)
	{
	}

	inline BoxThickness::BoxThickness(const boost::qvm::vec<std::pair<Length, Length>, 3> &values) :
		Values(values)
	{
	}

	inline BoxThickness::BoxThickness(Length value) :
		BoxThickness(value, value, value, value, value, value)
	{
	}

	inline BoxThickness::BoxThickness(std::pair<Length, Length> xValues, std::pair<Length, Length> yValues, std::pair<Length, Length> zValues) :
		BoxThickness(boost::qvm::vec<std::pair<Length, Length>, 3> { xValues, yValues, zValues })
	{
	}

	inline BoxThickness::BoxThickness(Length xNegative, Length xPositive, Length yNegative, Length yPosition, Length zNegative, Length zPosition) :
		BoxThickness
		(
			std::pair<Length, Length> { xNegative, xPositive },
			std::pair<Length, Length> { yNegative, yPosition },
			std::pair<Length, Length> { zNegative, zPosition }
		)
	{
	}

	inline bool BoxThickness::operator ==(const BoxThickness &rhs) const
	{
		return
			(X(Values) == X(rhs.Values)) and
			(Y(Values) == Y(rhs.Values)) and
			(Z(Values) == Z(rhs.Values));
	}

	inline bool BoxThickness::operator !=(const BoxThickness &rhs) const
	{
		return
			(X(Values) != X(rhs.Values)) or
			(Y(Values) != Y(rhs.Values)) or
			(Z(Values) != Z(rhs.Values));
	}

	inline BoxThickness &BoxThickness::operator +=(const BoxThickness &rhs)
	{
		X(Values).first += X(rhs.Values).first;
		X(Values).second += X(rhs.Values).second;
		Y(Values).first += Y(rhs.Values).first;
		Y(Values).second += Y(rhs.Values).second;
		Z(Values).first += Z(rhs.Values).first;
		Z(Values).second += Z(rhs.Values).second;
		
		return *this;
	}

	inline BoxThickness BoxThickness::operator +(const BoxThickness &rhs) const
	{
		return
			BoxThickness
			(
				boost::qvm::vec<std::pair<Length, Length>, 3>
				{
					std::pair<Length, Length> { X(Values).first + X(rhs.Values).first, X(Values).second + X(rhs.Values).second },
					std::pair<Length, Length> { Y(Values).first + Y(rhs.Values).first, Y(Values).second + Y(rhs.Values).second },
					std::pair<Length, Length> { Z(Values).first + Z(rhs.Values).first, Z(Values).second + Z(rhs.Values).second }
				}
			);
	}

	inline size_t BoxThickness::hash_code() const
	{
		return
			Utils::combined_hash
			(
				X(Values).first.value(), X(Values).second.value(),
				Y(Values).first.value(), Y(Values).second.value(),
				Z(Values).first.value(), Z(Values).second.value()
			);
	}

	inline boost::qvm::vec<BoxThickness::Length, 3> BoxThickness::GetCenterDelta() const
	{
		return
			{
				(X(Values).first - X(Values).second)/2,
				(Y(Values).first - Y(Values).second)/2,
				(Z(Values).first - Z(Values).second)/2
			};
	}

	inline boost::qvm::vec<BoxThickness::Length, 3> BoxThickness::GetSizeDelta() const
	{
		return
			{
				X(Values).first + X(Values).second,
				Y(Values).first + Y(Values).second,
				Z(Values).first + Z(Values).second
			};
	}
}

namespace std
{
	template <>
	struct hash<Unicorn::Xr::Styling::BoxThickness>
	{
		inline size_t operator ()(const Unicorn::Xr::Styling::BoxThickness &obj)
		{
			return obj.hash_code();
		}
	};
}

#endif
