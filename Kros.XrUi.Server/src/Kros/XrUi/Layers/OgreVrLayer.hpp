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

#ifndef Kros_XrUi_Layers_OgreVrLayer_hpp
#define Kros_XrUi_Layers_OgreVrLayer_hpp

#include <memory>
#include <unordered_map>

#include "Kros/XrUi/Layer.hpp"
#include "Kros/XrUi/View.hpp"

namespace Kros::XrUi::Layers
{
	//! \brief A virtual reality (VR) Layer implemented using OGRE.
	class OgreVrLayer :
		public Layer
	{
		public:
			//! \brief Represents one of the Viewer's Spaces, analogous to OpenXR's reference space types.
			enum class SpaceSpecOption
			{
				ViewerSpace,	//!< Use the Space of the Viewer itself, analogous to OpenXR's "Viewer" reference space type.
				// TODO: Local,
				StageSpace,		//!< Use Viewer.GetStageSpace(), analogous to OpenXR's "Stage" reference space type.
			};

			//! \brief Represents a specified Space for this OgreVrLayer to be rendered at.
			class SpaceSpec
			{
				public:
					static constexpr SpaceSpecOption ViewerSpace = SpaceSpecOption::ViewerSpace;
					static constexpr SpaceSpecOption StageSpace = SpaceSpecOption::StageSpace;

					SpaceSpec(Geometry::Space space);
					constexpr SpaceSpec(SpaceSpecOption option);

					Geometry::Space Compute(const Viewer *viewer) const;
				private:
					std::variant
					<
						Geometry::Space,
						SpaceSpecOption
					> mValue;
			};

			/*!
				\brief Construct

				\param specifiedSpace The specified space of the virtual world's origin.
				\param scene The OGRE scene to render.
				\param backgroundColor The background color to render behind the scene.
			*/
			OgreVrLayer(SpaceSpec specifiedSpace, Ogre::SceneManager *scene, Aux::Graphics::Colors::Colora backgroundColor);

			/*!
				\brief Construct

				\param specifiedSpace The specified space of the virtual world's origin.
				\param scene The OGRE scene to render.
				\param backgroundColor The background color to render behind the scene.
				\param imageEncoding The image encoding of the rendered images.
			*/
			OgreVrLayer
			(
				SpaceSpec specifiedSpace, Ogre::SceneManager *scene,
				Aux::Graphics::Colors::Colora backgroundColor, Aux::Media::Video::PixelImageEncoding imageEncoding
			);

			~OgreVrLayer();

			virtual LayerFrame Render(const Viewer *viewer) override;
		private:
			class ViewInfo;

			SpaceSpec mSpaceSpecified;
			Ogre::SceneManager *mScene;
			Aux::Graphics::Colors::Colora mBackgroundColor;
			Aux::Media::Video::PixelImageEncoding mImageEncoding;
			std::unordered_map<const View *, std::unique_ptr<ViewInfo>> mViewInfos;
			boost::units::quantity<boost::units::si::length> mNearClipDistance;

			virtual void HandleViewAdded(const View *view) override;
			virtual void HandleViewRemoved(const View *view) override;
	};

	inline OgreVrLayer::SpaceSpec::SpaceSpec(Geometry::Space space) :
		mValue(std::move(space))
	{
	}

	inline constexpr OgreVrLayer::SpaceSpec::SpaceSpec(SpaceSpecOption option) :
		mValue(option)
	{
	}

	inline Geometry::Space OgreVrLayer::SpaceSpec::Compute(const Viewer *viewer) const
	{
		if (auto space = std::get_if<Geometry::Space>(&mValue))
			return *space;
		else if (auto option = std::get_if<SpaceSpecOption>(&mValue))
		{
			switch (*option)
			{
				case SpaceSpecOption::ViewerSpace:
					return viewer->GetSpace();
				case SpaceSpecOption::StageSpace:
					return viewer->GetStageSpace();
			}
		}
		else
			throw std::bad_variant_access();
	}
}

#endif
