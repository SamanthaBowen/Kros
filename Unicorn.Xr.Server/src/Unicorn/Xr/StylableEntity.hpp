#ifndef Unicorn_Xr_StylableEntity_hpp
#define Unicorn_Xr_StylableEntity_hpp

#include "Entity.hpp"
#include "Styling/StyleSpec.hpp"

namespace Unicorn::Xr
{
	namespace Widgets
	{
		class Widget;
	}
	
	class StylableEntity :
		public Entity
	{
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
			std::unique_ptr<Styling::Style> mStyleEffectiveOldCache;
			
			virtual void OnEffectiveStyleChanged() override final;
			virtual void CacheEffectiveStyle() override final;
	};
}

#endif
