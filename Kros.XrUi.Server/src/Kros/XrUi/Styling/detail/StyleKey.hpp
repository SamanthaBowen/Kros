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

#ifndef Kros_XrUi_Styling_detail_StyleKey_hpp
#define Kros_XrUi_Styling_detail_StyleKey_hpp

#include <typeindex>
#include <unordered_set>
#include <Kros/Utils/enum_set.hpp>
#include <Kros/Utils/Pointers/value_ptr.hpp>

#include "../StyleTag.hpp"
#include "../StylePseudoTag.hpp"

#include "StyleKeyMask.hpp"

namespace Kros::XrUi
{
	class StylableEntity;
}

namespace Kros::XrUi::Styling::detail
{
	struct SimpleStyleKey
	{
		public:
			std::type_index Type;
			std::unordered_set<StyleTag> Tags;
			Utils::enum_set<StylePseudoTag> PseudoTags;

			SimpleStyleKey();
			SimpleStyleKey(const StylableEntity *entity);

			bool operator ==(const SimpleStyleKey &rhs) const;
			bool operator !=(const SimpleStyleKey &rhs) const;
			SimpleStyleKey operator &(const SimpleStyleKeyMask &rhs) &&;
			SimpleStyleKey &operator &=(const SimpleStyleKeyMask &rhs);
			size_t hash_code() const;

			void Update(const StylableEntity *entity);
		private:
			void AndAssign(const SimpleStyleKeyMask &rhs);
	};

	class StyleKey
	{
		public:
			StyleKey();
			StyleKey(const StylableEntity *entity);

			bool operator ==(const StyleKey &rhs) const;
			bool operator !=(const StyleKey &rhs) const;
			StyleKey operator &(const StyleKeyMask &rhs) &&;
			StyleKey &operator &=(const StyleKeyMask &rhs);
			size_t hash_code() const;

			void UpdateSimple(const StylableEntity *entity);
			void Update(const StylableEntity *entity);
		private:
			SimpleStyleKey mSimple;
			Utils::value_ptr<StyleKey> mDirectParent;

			size_t mHash;

			void Rehash();
			void AndAssign(const StyleKeyMask &rhs);
	};

	inline SimpleStyleKey SimpleStyleKey::operator &(const SimpleStyleKeyMask &rhs) &&
	{
		AndAssign(rhs);
		return std::move(*this);
	}

	inline SimpleStyleKey &SimpleStyleKey::operator &=(const SimpleStyleKeyMask &rhs)
	{
		AndAssign(rhs);
		return *this;
	}

	inline StyleKey StyleKey::operator &(const StyleKeyMask &rhs) &&
	{
		AndAssign(rhs);
		return std::move(*this);
	}

	inline StyleKey &StyleKey::operator &=(const StyleKeyMask &rhs)
	{
		AndAssign(rhs);
		return *this;
	}

	inline size_t StyleKey::hash_code() const
	{
		return mHash;
	}
}

namespace std
{
	template <>
	struct hash<Kros::XrUi::Styling::detail::StyleKey>
	{
		inline size_t operator()(const Kros::XrUi::Styling::detail::StyleKey &obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
