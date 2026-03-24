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

// HACK: Having this outside the include guard fixes declaration order problems.
#include "Parameter.hpp"

#ifndef Kros_XrUi_Scenes_Shaders_Subparameter_hpp
#define Kros_XrUi_Scenes_Shaders_Subparameter_hpp

#include <Kros/Utils/Hash/hash.hpp>

#include "Kros/XrUi/Scenes/Elements/Attribute.hpp"

namespace Kros::XrUi::Scenes
{
	class Subparameter
	{
		public:
			Subparameter(Parameter parameter);

			bool operator ==(const Subparameter& rhs) const;
			bool operator !=(const Subparameter& rhs) const;

			Subparameter operator /(Attribute rhs) const &;
			Subparameter&& operator /(Attribute rhs) &&;

			size_t hash_code() const;

			Parameter GetRoot() const;
			const std::vector<Attribute>& GetRelative() const;
		private:
			Parameter mParameter;
			std::vector<Attribute> mAttributes;
	};

	inline Subparameter::Subparameter(Parameter parameter) :
		mParameter(std::move(parameter))
	{
	}

	inline bool Subparameter::operator ==(const Subparameter& rhs) const
	{
		return
			(mParameter == rhs.mParameter) and
			(mAttributes == rhs.mAttributes);
	}

	inline bool Subparameter::operator !=(const Subparameter& rhs) const
	{
		return !(*this == rhs);
	}

	inline Subparameter Subparameter::operator /(Attribute rhs) const &
	{
		Subparameter result = mParameter;

		result.mAttributes.reserve(mAttributes.size() + 1);
		result.mAttributes.insert(result.mAttributes.begin(), mAttributes.begin(), mAttributes.end());
		result.mAttributes.push_back(std::move(rhs));

		return result;
	}

	inline Subparameter&& Subparameter::operator /(Attribute rhs) &&
	{
		mAttributes.push_back(std::move(rhs));
		return std::move(*this);
	}

	inline size_t Subparameter::hash_code() const
	{
		return Utils::collection_hash(mAttributes);
	}

	inline Parameter Subparameter::GetRoot() const
	{
		return mParameter;
	}

	inline const std::vector<Attribute>& Subparameter::GetRelative() const
	{
		return mAttributes;
	}
}

namespace std
{
	template <>
	struct hash<Kros::XrUi::Scenes::Subparameter>
	{
		inline size_t operator ()(const Kros::XrUi::Scenes::Subparameter& obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
