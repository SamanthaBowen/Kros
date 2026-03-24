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

#ifndef Kros_XrUi_Root_hpp
#define Kros_XrUi_Root_hpp

#include "StylableEntity.hpp"

namespace Ogre
{
	class SceneNode;
}

namespace Kros::XrUi
{
	namespace detail
	{
		class Theme;
	}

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
		friend XrUi::Entity;
		friend Layers::UiLayer;
		friend Widgets::LayerPreview;

		public:
			Root();
			virtual ~Root();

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
			std::unique_ptr<detail::Theme> mTheme;

			std::unordered_set<Widgets::LayerPreview *> mLayerPreviews;
			boost::signals2::signal<void (Widgets::LayerPreview *)> mLayerPreviewAdded;
			boost::signals2::signal<void (Widgets::LayerPreview *)> mLayerPreviewRemoved;

			void OnStylesheetChanged(const std::shared_ptr<Styling::Stylesheet> &oldStylesheet, const std::shared_ptr<Styling::Stylesheet> &newStylesheet);

			void AddLayerPreview(Widgets::LayerPreview *layerPreview);
			void RemoveLayerPreview(Widgets::LayerPreview *layerPreview);

			using Entity::GetSceneNode;
	};
}

#endif
