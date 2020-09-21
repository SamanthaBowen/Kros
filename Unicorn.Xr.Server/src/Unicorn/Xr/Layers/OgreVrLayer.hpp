#ifndef Unicorn_Xr_Layers_OgreVrLayer_hpp
#define Unicorn_Xr_Layers_OgreVrLayer_hpp

#include <unordered_map>

#include "Unicorn/Xr/Layer.hpp"
#include "Unicorn/Xr/View.hpp"

namespace Unicorn::Xr::Layers
{
	class OgreVrLayer :
		public Layer
	{
		public:
			enum class SpaceSpecOption
			{
				ViewerSpace,
				// TODO: Local,
				StageSpace,
			};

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

			OgreVrLayer(SpaceSpec specifiedSpace, Ogre::SceneManager *scene, Aux::Graphics::Colors::Colora backgroundColor);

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
			std::unordered_map<const View *, ViewInfo> mViewInfos;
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
