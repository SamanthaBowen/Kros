#ifndef Kros_XrUi_Widgets_Features_PictureView_hpp
#define Kros_XrUi_Widgets_Features_PictureView_hpp

#include <filesystem>

#include "Kros/XrUi/Graphics/Picture.hpp"
#include "Kros/XrUi/Layout/Alignment.hpp"
#include "Kros/XrUi/Scenes/MeshInstance.hpp"
#include "Kros/XrUi/Scenes/SamplerHandle.hpp"
#include "Kros/XrUi/Scenes/TextureUnitView.hpp"

#include "Feature.hpp"

namespace Ogre
{
	class Texture;
	class TextureUnitState;
}

namespace Kros::XrUi::Widgets::Features
{
	//! \brief A Feature that binds to a Picture.
	class PictureView :
		public Feature<std::shared_ptr<const Graphics::Picture>>
	{
		// TODO: Auto-Sizing.

		private:
			using Density = decltype(1.0 / std::declval<boost::units::quantity<boost::units::si::length>>());
		public:
			enum class ScaleMode
			{
				None	= 0, //!< Crop or keep at original size.
				Fit		= 1, //!< Scale down or up until it fits, maintaining aspect ratio.
				Stretch	= 2, //!< Stretch to reach boundaries.
				Fill	= 3, //!< Scale down or up until it fills, maintaining aspect ratio.
			};

			PictureView(std::filesystem::path picturePath);
			PictureView(const std::shared_ptr<const Graphics::Picture> &value);
			PictureView(const std::shared_ptr<Sources::Source<std::shared_ptr<const Graphics::Picture>>> &source);
			PictureView(const Utils::Text::utf8 &name);
			PictureView(const Utils::Text::utf8 &name, const std::shared_ptr<const Graphics::Picture> &value);
			PictureView(const Utils::Text::utf8 &name, const std::shared_ptr<Sources::Source<std::shared_ptr<const Graphics::Picture>>> &source);

			template <typename U>
			PictureView(const Utils::Text::utf8 &name, const std::shared_ptr<Sources::Source<U>> &source) :
				PictureView(name, std::make_shared<Sources::AdapterSource<std::shared_ptr<const Graphics::Picture>>>(source))
			{
			}

			virtual ~PictureView();

			Layout::Alignment GetAlignment() const;
			void SetAlignment(const Layout::Alignment &alignment);

			ScaleMode GetDownscaleMode() const;
			void SetDownscaleMode(ScaleMode downscaleMode);

			ScaleMode GetUpscaleMode() const;
			void SetUpscaleMode(ScaleMode upscaleMode);

			Density GetPixelDensity() const;
			void SetPixelDensity(Density pixelDensity);
		private:
			// TODO: Don't directly use Ogre.

			std::unique_ptr<Scenes::MeshInstance> mCanvas;
			std::shared_ptr<Graphics::RasterPicture> mRasterized;
			Scenes::DynamicImageHandle mTexture;
			Scenes::SamplerHandle mSampler;
			std::shared_ptr<Scenes::TextureUnitView> mTextureUnitView;

			// TODO: mBackgroundPictureSource;
			Sources::WrapperSource<Layout::Alignment> mAlignmentSource;
			Sources::WrapperSource<ScaleMode> mDownscaleModeSource;
			Sources::WrapperSource<ScaleMode> mUpscaleModeSource;
			Sources::WrapperSource<Density> mPixelDensitySource;

			virtual void HandleSizeChanged(const Geometry::Size &oldSize, const Geometry::Size &newSize) override;
			virtual void HandleThemeChanged() override;

			virtual void HandleValueChanged
			(
				const std::optional<std::shared_ptr<const Graphics::Picture>> &oldValue,
				const std::optional<std::shared_ptr<const Graphics::Picture>> &newValue
			) override;

			void ClearOgre();
			void UpdatePicture();
			void UpdateRasterization();
			void UpdateAlignmentAndScaleMode();
	};
}

#endif
