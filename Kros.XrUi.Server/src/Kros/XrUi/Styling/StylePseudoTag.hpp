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

#ifndef Kros_XrUi_Styling_StylePseudoTag_hpp
#define Kros_XrUi_Styling_StylePseudoTag_hpp

#include <cstdint>
#include <bitset>
#include <Kros/Utils/array_view.hpp>

namespace Kros::XrUi
{
	class UiElement;
}

namespace Kros::XrUi::Styling
{
	/*!
		\brief A tag attached to and removed from a StylableEntity based on its state.

		This is analogous to CSS's pseudo-class.
	*/
	enum class StylePseudoTag :
		uint8_t
	{
		// Containment
		UserArrangeable,
		BeingDragged,

		// Gestures
		Grabbed,

		// Widgets with Direction
		DirectionHorizontal,
		DirectionVertical,

		// Buttons
		Pressed,
		Untoggled,
		Toggled,
	};
	
	inline std::string to_string(StylePseudoTag tag)
	{
		switch (tag)
		{
			case StylePseudoTag::UserArrangeable:
				return "userarrangeable";
			case StylePseudoTag::BeingDragged:
				return "beingdragged";
			
			case StylePseudoTag::Grabbed:
				return "grabbed";
			
			case StylePseudoTag::DirectionHorizontal:
				return "direction-horizontal";
			case StylePseudoTag::DirectionVertical:
				return "direction-vertical";
			
			case StylePseudoTag::Pressed:
				return "pressed";
			case StylePseudoTag::Untoggled:
				return "untoggled";
			case StylePseudoTag::Toggled:
				return "toggled";
		}
	}
	
	//! \brief Represents a switch that toggles one or more StylePseudoTags within a Widget.
	template <size_t N = 1>
	class StylePseudoTagSwitch;
	
	namespace detail
	{
		class StylePseudoTagSwitchBase
		{
			template <size_t N>
			friend class Styling::StylePseudoTagSwitch;
			
			private:
				UiElement *mUiElement;
				
				StylePseudoTagSwitchBase(UiElement *uiElement);
				
				unsigned long GetHasStylePseudoTags(Utils::array_view<Styling::StylePseudoTag> tags) const;
				void SetHasStylePseudoTags(Utils::array_view<Styling::StylePseudoTag> tags, unsigned long flags);
				void ReleaseStylePseudoTagSwitches(Utils::array_view<Styling::StylePseudoTag> tags);
		};
	}
	
	template <size_t N>
	class StylePseudoTagSwitch :
		private detail::StylePseudoTagSwitchBase
	{
		friend XrUi::UiElement;
		
		public:
			StylePseudoTagSwitch() = delete;
			StylePseudoTagSwitch(const StylePseudoTagSwitch &) = delete;
			~StylePseudoTagSwitch();
			
			std::bitset<N> Get() const;
			void Set(std::bitset<N> flags);
		private:
			UiElement *mUiElement;
			std::array<StylePseudoTag, N> mTags;
			
			template <typename... Tags>
			StylePseudoTagSwitch(UiElement *uiElement, Tags &&... tags);
	};
	
	template <>
	class StylePseudoTagSwitch<1> :
		private detail::StylePseudoTagSwitchBase
	{
		friend XrUi::UiElement;
		
		public:
			StylePseudoTagSwitch() = delete;
			StylePseudoTagSwitch(const StylePseudoTagSwitch &) = delete;
			~StylePseudoTagSwitch();
			
			bool Get() const;
			void Set(bool flag);
		private:
			UiElement *mUiElement;
			StylePseudoTag mTag;
			
			StylePseudoTagSwitch(UiElement *uiElement, StylePseudoTag tag);
	};
	
	template <size_t N>
	template <typename... Tags>
	inline StylePseudoTagSwitch<N>::StylePseudoTagSwitch(UiElement *uiElement, Tags &&... tags) :
		StylePseudoTagSwitchBase(uiElement),
		mTags({ std::forward<Tags>(tags)... })
	{
	}
	
	template <size_t N>
	StylePseudoTagSwitch<N>::~StylePseudoTagSwitch()
	{
		ReleaseStylePseudoTagSwitches(mTags);
	}
	
	template <size_t N>
	std::bitset<N> StylePseudoTagSwitch<N>::Get() const
	{
		return GetHasStylePseudoTags(mTags);
	}
	
	template <size_t N>
	void StylePseudoTagSwitch<N>::Set(std::bitset<N> flags)
	{
		SetHasStylePseudoTags(mTags, flags.to_ulong());
	}
}

#endif
