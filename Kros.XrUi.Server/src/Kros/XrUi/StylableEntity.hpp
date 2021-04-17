// HACK: This is outside the include guard so that the project will compile.
#include "Entity.hpp"

#ifndef Kros_XrUi_StylableEntity_hpp
#define Kros_XrUi_StylableEntity_hpp

#include <boost/flyweight.hpp>

#include "Styling/StyleSpec.hpp"

namespace Kros::XrUi
{
	class Root;
	class UiElement;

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
			
			//! \param handler A function object with signiture `void (const Styling::Style &oldValue, const Styling::Style &newValue)`.
			template <typename Handler>
			boost::signals2::connection AddEffectiveStyleChangedHandler(Handler &&handler);
		protected:
			virtual void HandleEffectiveStyleChanged(const Styling::Style &oldStyle, const Styling::Style &newStyle) {}
		private:
			boost::signals2::signal<void (const Styling::Style &, const Styling::Style &)> mStyleEffectiveChanged;

			Styling::StyleSpec mStyleSpecified;
			//boost::flyweight<Styling::Style> mStyleEffective;
			Styling::Style mStyleEffective;

			virtual void UpdateEffectiveStyle() override final;
	};

	template <typename Handler>
	inline boost::signals2::connection StylableEntity::AddEffectiveStyleChangedHandler(Handler &&handler)
	{
		return mStyleEffectiveChanged.connect(std::forward<Handler>(handler));
	}
}

#endif
