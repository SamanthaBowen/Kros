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
	namespace Layers
	{
		class UiLayer;
	}

	namespace Widgets
	{
		class LayerPreview;
	}

	/*!
		\brief A root Entity of which all entities are children of.
	*/
	class Root :
		public StylableEntity
	{
		friend Xr::Entity;
		friend Layers::UiLayer;
		friend Widgets::LayerPreview;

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

			//! \brief Process a gesture and check for propogation and targeting for this and all its children.
			void InjectGesture(std::shared_ptr<Gestures::Gesture> gesture);

		// HACK: This should not be public. In fact, detail::Theme should be merged with Styling.
		public:
			//! \brief Get the detail::Theme associated with this entity.
			const detail::Theme &GetTheme() const;

		private:
			std::shared_ptr<Styling::Stylesheet> mStylesheetSpecified;
			detail::Theme mTheme;

			std::unordered_set<Widgets::LayerPreview *> mLayerPreviews;
			boost::signals2::signal<void (Widgets::LayerPreview *)> mLayerPreviewAdded;
			boost::signals2::signal<void (Widgets::LayerPreview *)> mLayerPreviewRemoved;

			using Entity::SetParent;
			
			void OnStylesheetChanged(const std::shared_ptr<Styling::Stylesheet> &oldStylesheet, const std::shared_ptr<Styling::Stylesheet> &newStylesheet);

			void AddLayerPreview(Widgets::LayerPreview *layerPreview);
			void RemoveLayerPreview(Widgets::LayerPreview *layerPreview);
	};
}

#endif
