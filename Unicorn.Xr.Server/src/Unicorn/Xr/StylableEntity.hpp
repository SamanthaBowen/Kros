// HACK: This is outside the include guard so that the project will compile.
#include "Entity.hpp"

#ifndef Unicorn_Xr_StylableEntity_hpp
#define Unicorn_Xr_StylableEntity_hpp

#include <boost/flyweight.hpp>

#include "Styling/StyleSpec.hpp"

namespace Unicorn::Xr
{
	class Root;

	namespace Widgets
	{
		class Widget;
	}

	/*!
		\brief Base class of Entities that can be styled by the programmer.
	*/
	class StylableEntity :
		public Entity
	{
		friend Root;
		friend Widgets::Widget;

		public:
			StylableEntity(const Utils::Text::utf8 &name);
			StylableEntity(Utils::Text::utf8 &&name);

			virtual ~StylableEntity() = default;
			
			const Styling::StyleSpec &GetSpecifiedStyle() const;
			void SetSpecifiedStyle(Styling::StyleSpec style);
			virtual Styling::Style GetEffectiveStyle() const override final;
			bool GetHasStyleTag(Styling::StyleTag tag) const;
			
			template <typename Handler>
			boost::signals2::connection AddEffectiveStyleChangedHandler(Handler &&handler)
			{ return mStyleEffectiveChanged.connect(std::forward<Handler>(handler)); }
		protected:
			virtual void HandleEffectiveStyleChanged(const Styling::Style &oldStyle, const Styling::Style &newStyle) {}
		private:
			boost::signals2::signal<void (const Styling::Style &, const Styling::Style &)> mStyleEffectiveChanged;

			Styling::StyleSpec mStyleSpecified;
			//boost::flyweight<Styling::Style> mStyleEffective;
			Styling::Style mStyleEffective;

			virtual void UpdateEffectiveStyle() override final;
	};
}

#endif
