#ifndef Unicorn_Xr_Root_hpp
#define Unicorn_Xr_Root_hpp

#include "StylableEntity.hpp"
#include "detail/Theme.hpp"

namespace Ogre
{
	class SceneNode;
}

namespace Unicorn::Xr
{
	/*!
		\brief A root Entity of which all entities are children of.
	*/
	class Root :
		public StylableEntity
	{
		public:
			Root();

			// Let child system be public for Root.
			using Entity::GetChildren;
			using Entity::AddChild;
			using Entity::AddChildUnowned;
			using Entity::RemoveChild;
			using Entity::AddChildAddedHandler;
			using Entity::RemoveChildAddedHandler;
			using Entity::AddChildRemovedHandler;
			using Entity::RemoveChildRemovedHandler;

			virtual std::shared_ptr<Styling::Stylesheet> GetSpecifiedStylesheet() const override final;
			void SetSpecifiedStylesheet(std::shared_ptr<Styling::Stylesheet> stylesheet);
			//virtual Styling::Style GetEffectiveStyle() const override final;
			
			const detail::Theme &GetTheme() const;
			void InjectGesture(std::shared_ptr<Gestures::Gesture> gesture);
		private:
			std::shared_ptr<Styling::Stylesheet> mStylesheetSpecified;
			detail::Theme mTheme;

			using Entity::SetParent;
			
			void OnStylesheetChanged(const std::shared_ptr<Styling::Stylesheet> &oldStylesheet, const std::shared_ptr<Styling::Stylesheet> &newStylesheet);
	};
}

#endif
