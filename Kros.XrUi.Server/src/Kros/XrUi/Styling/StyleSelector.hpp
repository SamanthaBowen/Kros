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

#ifndef Kros_XrUi_Styling_StyleSelector_hpp
#define Kros_XrUi_Styling_StyleSelector_hpp

#include <typeindex>
#include <unordered_set>
#include <unordered_map>

#include <Kros/Utils/Hash/hash.hpp>
#include <Kros/Utils/Pointers/value_ptr.hpp>

#include "StyleTag.hpp"
#include "StylePseudoTag.hpp"
#include "detail/StyleKeyMask.hpp"

namespace Kros::XrUi
{
	class StylableEntity;
}

namespace Kros::XrUi::Styling
{
	class StyleSelector;

	namespace detail
	{
		class SimpleStyleSelector
		{
			friend StyleSelector;

			public:
				template <typename T>
				static SimpleStyleSelector GetTypeSelector();

				bool operator ==(const SimpleStyleSelector &rhs) const;
				bool operator !=(const SimpleStyleSelector &rhs) const;

				// TODO: Replace with operator <=>
				int compare(const SimpleStyleSelector &rhs) const;

				SimpleStyleSelector operator &(const SimpleStyleSelector &rhs) const&;
				SimpleStyleSelector operator &(SimpleStyleSelector &&rhs) &&;

				size_t hash_code() const;

				bool Selects(const StylableEntity *entity) const;
				void SetKeyMask(SimpleStyleKeyMask &mask) const;
			private:
				static std::unordered_map<std::type_index, bool (*)(const StylableEntity *)> sIsFunctions;

				std::unordered_set<StyleTag> mTags;
				std::unordered_set<StylePseudoTag> mPseudoTags;
				std::unordered_set<std::type_index> mTypes;

				SimpleStyleSelector() = default;
				SimpleStyleSelector(StyleTag type);
				SimpleStyleSelector(StylePseudoTag type);
				SimpleStyleSelector(std::type_index type);

				void WriteToStringStream(std::stringstream &stream) const;
		};

		template <typename T>
		inline SimpleStyleSelector SimpleStyleSelector::GetTypeSelector()
		{
			std::type_index type = typeid(T);
			
			if (sIsFunctions.count(type) <= 0)
				sIsFunctions.emplace(type, [](const StylableEntity *e) -> bool { return dynamic_cast<const T *>(e); });
			
			return SimpleStyleSelector(type);
		}

		inline bool SimpleStyleSelector::operator ==(const SimpleStyleSelector &rhs) const
		{
			return
				std::equal(mTags.begin(), mTags.end(), rhs.mTags.begin(), rhs.mTags.end()) and
				std::equal(mPseudoTags.begin(), mPseudoTags.end(), rhs.mPseudoTags.begin(), rhs.mPseudoTags.end()) and
				std::equal(mTypes.begin(), mTypes.end(), rhs.mTypes.begin(), rhs.mTypes.end());
		}

		inline bool SimpleStyleSelector::operator !=(const SimpleStyleSelector &rhs) const
		{
			return
				!std::equal(mTags.begin(), mTags.end(), rhs.mTags.begin(), rhs.mTags.end()) or
				!std::equal(mPseudoTags.begin(), mPseudoTags.end(), rhs.mPseudoTags.begin(), rhs.mPseudoTags.end()) or
				!std::equal(mTypes.begin(), mTypes.end(), rhs.mTypes.begin(), rhs.mTypes.end());
		}

		inline int SimpleStyleSelector::compare(const SimpleStyleSelector &rhs) const
		{
			// Tags have the 1st highest specificty
			if (mTags.size() < rhs.mTags.size())
				return -1;
			else if (mTags.size() > rhs.mTags.size())
				return 1;
			else
			{
				if (std::lexicographical_compare(mTags.begin(), mTags.end(), rhs.mTags.begin(), rhs.mTags.end()))
					return -1;
				else if (std::lexicographical_compare(rhs.mTags.begin(), rhs.mTags.end(), mTags.begin(), mTags.end()))
					return 1;
			}

			// Pseudo Tags have the 2nd highest specificity.
			// TODO: Use mPseudoTags.size() <=> rhs.mPseudoTags.size()
			if (mPseudoTags.size() < rhs.mPseudoTags.size())
				return -1;
			else if (mPseudoTags.size() > rhs.mPseudoTags.size())
				return 1;
			else
			{
				if (std::lexicographical_compare(mPseudoTags.begin(), mPseudoTags.end(), rhs.mPseudoTags.begin(), rhs.mPseudoTags.end()))
					return -1;
				else if (std::lexicographical_compare(rhs.mPseudoTags.begin(), rhs.mPseudoTags.end(), mPseudoTags.begin(), mPseudoTags.end()))
					return 1;
			}

			// Types have the 3rd highest specificity.
			// TODO: Use mTypes.size() <=> rhs.mTypes.size()
			if (mTypes.size() < rhs.mTypes.size())
				return -1;
			else if (mTypes.size() > rhs.mTypes.size())
				return 1;
			else
			{
				if (std::lexicographical_compare(mTypes.begin(), mTypes.end(), rhs.mTypes.begin(), rhs.mTypes.end()))
					return -1;
				else if (std::lexicographical_compare(rhs.mTypes.begin(), rhs.mTypes.end(), mTypes.begin(), mTypes.end()))
					return 1;
			}

			return 0;
		}

		inline size_t SimpleStyleSelector::hash_code() const
		{
			// TODO: Can't combined_hash just use hasher, which will use collection_hash when needed?
			return
				Utils::combined_hash
				(
					Utils::wrap_collection_to_hash(mTags),
					Utils::wrap_collection_to_hash(mPseudoTags),
					Utils::wrap_collection_to_hash(mTypes)
				);
		}
	}
}

namespace std
{
	template <>
	struct hash<Kros::XrUi::Styling::detail::SimpleStyleSelector>
	{
		size_t operator ()(const Kros::XrUi::Styling::detail::SimpleStyleSelector &obj) const
		{
			return obj.hash_code();
		}
	};
}

namespace Kros::XrUi::Styling
{
	class Stylesheet;

	/*!
		\brief A condition that a StylableEntity must meet for the associated StyleBlock to apply.

		This is similar to CSS's selector.
	*/
	class StyleSelector
	{
		friend Stylesheet;

		public:
			static StyleSelector GetUniversalSelector();
			static StyleSelector GetTagSelector(StyleTag tag);
			static StyleSelector GetPseudoTagSelector(StylePseudoTag tag);

			template <typename T>
			static StyleSelector GetTypeSelector();

			StyleSelector() = default;
			StyleSelector(StyleTag tag);
			StyleSelector(StylePseudoTag tag);

			bool operator ==(const StyleSelector &rhs) const;
			bool operator !=(const StyleSelector &rhs) const;

			// TODO: Replace with operator <=>
			int compare(const StyleSelector &rhs) const;

			bool operator <(const StyleSelector &rhs) const;

			StyleSelector operator !() const&;
			StyleSelector operator !() &&;
			StyleSelector operator &(const StyleSelector &rhs) const&;
			StyleSelector operator &(StyleSelector &&rhs) &&;

			size_t hash_code() const;
			std::string to_string() const;

			StyleSelector GetAsDirectParentSelector() const;
			//StyleSelector GetAsIndirectParentSelector() const;
			bool Selects(const StylableEntity *entity) const;
		private:
			detail::SimpleStyleSelector mSimple;

			Utils::value_ptr<StyleSelector> mDirectParentSelector;
			//Utils::value_ptr<StyleSelector> mIndirectParentSelector;

			Utils::value_ptr<StyleSelector> mNotSelector;

			StyleSelector(detail::SimpleStyleSelector &&other);

			void SetKeyMask(detail::StyleKeyMask &mask) const;
	};

	inline StyleSelector::StyleSelector(StyleTag tag) :
		mSimple(tag)
	{
	}

	inline StyleSelector::StyleSelector(StylePseudoTag tag) :
		mSimple(tag)
	{
	}

	inline StyleSelector operator &(StyleTag lhs, const StyleSelector &rhs)
	{
		return StyleSelector(lhs) & rhs;
	}

	inline StyleSelector operator &(StyleTag lhs, StyleSelector &&rhs)
	{
		return StyleSelector(lhs) & std::move(rhs);
	}

	inline StyleSelector StyleSelector::GetUniversalSelector()
	{
		return StyleSelector();
	}

	inline StyleSelector StyleSelector::GetTagSelector(StyleTag tag)
	{
		return StyleSelector(tag);
	}

	inline StyleSelector StyleSelector::GetPseudoTagSelector(StylePseudoTag tag)
	{
		return StyleSelector(tag);
	}

	template <typename T>
	inline StyleSelector StyleSelector::GetTypeSelector()
	{
		return StyleSelector(detail::SimpleStyleSelector::GetTypeSelector<T>());
	}

	inline bool StyleSelector::operator ==(const StyleSelector &rhs) const
	{
		return
			(mSimple == rhs.mSimple) and
			(mDirectParentSelector == rhs.mDirectParentSelector);// and
			//(mIndirectParentSelector == rhs.mIndirectParentSelector);
	}

	inline bool StyleSelector::operator !=(const StyleSelector &rhs) const
	{
		return
			(mSimple != rhs.mSimple) or
			(mDirectParentSelector != rhs.mDirectParentSelector);// or
			//(mIndirectParentSelector != rhs.mIndirectParentSelector);
	}

	inline int StyleSelector::compare(const StyleSelector &rhs) const
	{
		// Tags, Pseudo Tags, and Types have the 1st, 2nd, and 3rd highest specificty
		const int simpleSelectorOrder = mSimple.compare(rhs.mSimple);

		if (simpleSelectorOrder != 0)
			return simpleSelectorOrder;

		// Parent Selectors have the lowest specificity.
		const int directParentSelectorOrder =
			mDirectParentSelector ?
				(rhs.mDirectParentSelector ? mDirectParentSelector->compare(*rhs.mDirectParentSelector) : 1) :
				(rhs.mDirectParentSelector ? -1 : 0);

		/*
		if (directParentSelectorOrder != 0)
			return directParentSelectorOrder;

		return
			mIndirectParentSelector ?
				(rhs.mIndirectParentSelector ? mIndirectParentSelector->compare(*rhs.mIndirectParentSelector) : 1) :
				(rhs.mIndirectParentSelector ? -1 : 0);
		*/

		return directParentSelectorOrder;
	}

	inline bool StyleSelector::operator <(const StyleSelector &rhs) const
	{
		return compare(rhs) < 0;
	}

	inline size_t StyleSelector::hash_code() const
	{
		return
			Utils::combined_hash
			(
				mSimple,
				mDirectParentSelector//,
				//mIndirectParentSelector
			);
	}

	inline StyleSelector StyleSelector::GetAsDirectParentSelector() const
	{
		StyleSelector result;
		result.mDirectParentSelector = *this;

		return result;
	}

	/*
	inline StyleSelector StyleSelector::GetAsIndirectParentSelector() const
	{
		StyleSelector result;
		result.mIndirectParentSelector = *this;

		return result;
	}
	*/
}

namespace std
{
	template <>
	struct hash<Kros::XrUi::Styling::StyleSelector>
	{
		size_t operator ()(const Kros::XrUi::Styling::StyleSelector &obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
