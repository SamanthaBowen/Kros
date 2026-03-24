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

// HACK: This is outside the include guard so that the project will compile.
#include "Entity.hpp"

#ifndef Kros_XrUi_StylableEntity_hpp
#define Kros_XrUi_StylableEntity_hpp

#include <boost/flyweight.hpp>

#include "Styling/StyleSpec.hpp"
#include "Styling/detail/StyleKey.hpp"

namespace Kros::XrUi
{
	class Root;
	class UiElement;

	namespace Styling
	{
		class Stylesheet;

		namespace detail
		{
			class StyleKey;
		}
	}

	namespace Widgets
	{
		class Widget;
	}

	//! \brief Base class of Entities that can be styled by the programmer.
	class StylableEntity :
		public Entity
	{
		friend Root;
		friend UiElement;
		friend Styling::Stylesheet;
		friend Styling::detail::StyleKey;
		friend Widgets::Widget;

		public:
			StylableEntity(const Utils::Text::utf8 &name);
			StylableEntity(Utils::Text::utf8 &&name);

			virtual ~StylableEntity() = default;
			
			//! \brief Get the style specification set by the programmer.
			const Styling::StyleSpec &GetSpecifiedStyle() const;

			//! \brief Set the style specification set by the programmer.
			void SetSpecifiedStyle(Styling::StyleSpec style);

			/*!
				\brief Get the computed Style.

				The effective Style is computed from this Entity's style specification, this Entity's type, and any applicable Stylesheets.
			*/
			virtual const Styling::Style &GetEffectiveStyle() const override final;

			// TODO: Should this not cascade style tags?
			bool GetHasStyleTag(Styling::StyleTag tag) const;	//!< Get whether the given style tag is set in the style specification.

			virtual bool GetHasStylePseudoTag(Styling::StylePseudoTag tag) const { return false; }

			virtual std::pair<const Styling::StylePseudoTag *, const Styling::StylePseudoTag *> GetStylePseudoTags() const
			{
				return { nullptr, nullptr };
			}
			
			//! \param handler A function object with signiture `void (const Styling::Style &oldValue, const Styling::Style &newValue)`.
			template <typename Handler>
			boost::signals2::connection AddEffectiveStyleChangedHandler(Handler &&handler);
		protected:
			virtual void HandleEffectiveStyleChanged(const Styling::Style &oldStyle, const Styling::Style &newStyle) {}
		private:
			boost::signals2::signal<void (const Styling::Style &, const Styling::Style &)> mStyleEffectiveChanged;

			Styling::StyleSpec mStyleSpecified;
			const StylableEntity *mPreviousStylesheetProvider;
			Styling::detail::StyleKey mStyleKeyMasked;
			//boost::flyweight<Styling::Style> mStyleEffective;
			Styling::Style mStyleEffective;

			Styling::StyleBlock GetCascadedStyle() const;
			std::optional<std::reference_wrapper<const Styling::Style>> GetInheritedStyle() const;
			Styling::detail::StyleKeyMask GetCascadedStyleKeyMask() const;

			virtual void InvalidateStyleKey() override final;
			virtual void InvalidateParentStyleKey() override final;
			virtual void InvalidateStylesheets() override final;
			virtual void InvalidateSpecifiedStyleBlock() override final;
			virtual void InvalidateInheritedStyle() override final;

			void UpdateStyleKey();
	};

	template <typename Handler>
	inline boost::signals2::connection StylableEntity::AddEffectiveStyleChangedHandler(Handler &&handler)
	{
		return mStyleEffectiveChanged.connect(std::forward<Handler>(handler));
	}
}

#endif
