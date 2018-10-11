#ifndef Unicorn_Xr_Graphics_detail_OpencvPicture_hpp
#define Unicorn_Xr_Graphics_detail_OpencvPicture_hpp

#include <iostream>
#include <memory>
#include <optional>

#include <opencv2/core/mat.hpp>

#include <Unicorn/Aux/Graphics/Colors/IccProfile.hpp>

#include "../RasterPicture.hpp"

namespace Unicorn::Xr::Graphics::detail
{
	class OpencvPicture :
		public RasterPicture
	{
		public:
			struct unflipped_matrix_by_ref_tag;

			enum class Colorspace
			{
				BGR,
				BGRA,
				RGB,
				RGBA,
				/*
				GRAY,
				BGR565,
				BGR555,
				XYZ,
				YCrCb,
				HSV,
				CieLab,
				CieLuv,
				HLS,
				YUV
				*/
			};

			struct Metadata
			{
				Colorspace Colorspace;
				std::shared_ptr<const Aux::Graphics::Colors::IccProfile> IccProfile;
				std::optional<boost::qvm::vec<Density, 2>> PixelDensity;

				Metadata();
				Metadata(Density pixelDensity);
			};

			OpencvPicture(const Utils::Text::utf8 &uri);
			OpencvPicture(const Utils::Text::utf8 &uri, Density defaultPixelDensity);
			OpencvPicture(const cv::Mat &matrix, const Metadata &metadata);
			OpencvPicture(const cv::Mat &matrix, const Metadata &metadata, const unflipped_matrix_by_ref_tag &tag);
			virtual ~OpencvPicture() = default;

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
			cv::Mat mMatrix;
			const Metadata mMetadata;

			std::shared_ptr<const Aux::Graphics::Colors::IccProfile> GetEffectiveIccProfile() const;

			template <typename T>
			void FillBufferImpl(GamutTarget gamutTarget, T (&buffer)[]) const;
	};

	inline OpencvPicture::Metadata::Metadata() :
		Colorspace(Colorspace::BGR),
		IccProfile(nullptr),
		PixelDensity(std::nullopt)
	{
	}

	inline OpencvPicture::Metadata::Metadata(Density pixelDensity) :
		Colorspace(Colorspace::BGR),
		IccProfile(nullptr),
		PixelDensity(boost::qvm::vec<OpencvPicture::Density, 2>{ pixelDensity, pixelDensity })
	{
	}
}

#endif
