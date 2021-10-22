#ifndef Kros_XrUi_Graphics_detail_FreeImagePicture_hpp
#define Kros_XrUi_Graphics_detail_FreeImagePicture_hpp

#include <filesystem>
#include <iostream>
#include <memory>

#include <Kros/Aux/Graphics/Colors/IccProfile.hpp>

#include "../RasterPicture.hpp"

namespace Kros::XrUi::Graphics::detail
{
	class FreeImagePicture :
		public RasterPicture
	{
		public:
			FreeImagePicture(std::unique_ptr<std::istream> &&stream);
			FreeImagePicture(std::filesystem::path filePath);
			virtual ~FreeImagePicture();

			virtual std::shared_ptr<RasterPicture> Rasterize(Density minimumPixelDensity) const override final;

			virtual std::optional<boost::qvm::vec<Density, 2>> GetPixelDensity() const override final;
			virtual boost::qvm::vec<size_t, 2> GetResolution() const override final;
			virtual void FillBuffer(Aux::Graphics::Colors::Colora (&buffer)[]) const override final;

			virtual void FillBuffer(GamutTarget gamutTarget, Aux::Graphics::Colors::Rgba<uint8_t> (&buffer)[]) const override final;
			virtual void FillBuffer(GamutTarget gamutTarget, Aux::Graphics::Colors::Rgba<uint16_t> (&buffer)[]) const override final;
			virtual void FillBuffer(GamutTarget gamutTarget, Aux::Graphics::Colors::Rgba<float> (&buffer)[]) const override final;

			virtual void FillBuffer(GamutTarget gamutTarget, Aux::Graphics::Colors::Rgb<uint8_t> (&buffer)[]) const override final;
			virtual void FillBuffer(GamutTarget gamutTarget, Aux::Graphics::Colors::Rgb<uint16_t> (&buffer)[]) const override final;
			virtual void FillBuffer(GamutTarget gamutTarget, Aux::Graphics::Colors::Rgb<float> (&buffer)[]) const override final;

			std::shared_ptr<const Aux::Graphics::Colors::IccProfile> GetIccProfile() const;
		private:
			struct FreeImageImpl;

			FreeImageImpl *mImpl;

			FreeImagePicture(FreeImageImpl *impl);

			std::shared_ptr<const Aux::Graphics::Colors::IccProfile> GetEffectiveIccProfile() const;

			template <typename T>
			void FillBufferImpl(GamutTarget gamutTarget, T (&buffer)[]) const;
	};
}

#endif
