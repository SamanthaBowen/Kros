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

#ifndef Kros_Sdk_Simulator_RlPositioning_hpp
#define Kros_Sdk_Simulator_RlPositioning_hpp

#include <optional>
#include <variant>
#include <Kros/Utils/Pointers/fake_ptr.hpp>
#include <Kros/Utils/Geometry/Ray.hpp>

namespace Kros::Sdk::Simulator
{
	class RlPositioning;

	template <typename T>
	const T *get_if(const RlPositioning *obj);

	/*!
		\brief Represents the known constraints on the position of an RlPoint.

		It may either be an single position, a ray along which the point may be, or completely unknown or nonexistent.
	*/
	class RlPositioning
	{
		template <typename T>
		friend const T *Simulator::get_if(const RlPositioning *obj);

		public:
			RlPositioning();
			RlPositioning(std::nullopt_t);
			RlPositioning(boost::qvm::vec<boost::units::quantity<boost::units::si::length>, 3> position);
			RlPositioning(Utils::Geometry::Ray ray);

			RlPositioning Transformed(Utils::Geometry::Pose pose) const;
			RlPositioning Transformed(std::optional<Utils::Geometry::Pose> pose) const;
		private:
			std::variant
			<
				std::nullopt_t,
				boost::qvm::vec<boost::units::quantity<boost::units::si::length>, 3>,
				Utils::Geometry::Ray
			>
			mValue;
	};

	template <typename T>
	const T *get_if(const RlPositioning *obj)
	{
		return std::get_if<T>(&(obj->mValue));
	}

	inline RlPositioning::RlPositioning() :
		RlPositioning(std::nullopt)
	{
	}

	inline RlPositioning::RlPositioning(std::nullopt_t no) :
		mValue(no)
	{
	}

	inline RlPositioning::RlPositioning(boost::qvm::vec<boost::units::quantity<boost::units::si::length>, 3> position) :
		mValue(position)
	{
	}

	inline RlPositioning::RlPositioning(Utils::Geometry::Ray ray) :
		mValue(ray)
	{
	}

	inline RlPositioning RlPositioning::Transformed(Utils::Geometry::Pose pose) const
	{
		if (std::get_if<std::nullopt_t>(&mValue))
			return RlPositioning();
		else if (const auto *position = std::get_if<boost::qvm::vec<boost::units::quantity<boost::units::si::length>, 3>>(&mValue))
			return RlPositioning(pose.Position + pose.Orientation * *position);
		else if (const auto *ray = std::get_if<Utils::Geometry::Ray>(&mValue))
			return RlPositioning(ray->Transformed(pose));
		else
			throw std::bad_variant_access();
	}

	inline RlPositioning RlPositioning::Transformed(std::optional<Utils::Geometry::Pose> pose) const
	{
		if (pose)
			return Transformed(*pose);
		else
			return RlPositioning();
	}
}

#endif
