#ifndef Unicorn_Xr_Graphics_RasterPicture_hpp
#define Unicorn_Xr_Graphics_RasterPicture_hpp

#include <Unicorn/Aux/Graphics/Colors/Color.hpp>
#include <Unicorn/Aux/Graphics/Colors/Rgb.hpp>
#include <Unicorn/Aux/Graphics/Colors/IccProfile.hpp>
#include <Unicorn/Aux/Graphics/Colors/RenderingIntent.hpp>

#include "Picture.hpp"

namespace Unicorn::Xr::Graphics
{
	class RasterPicture :
		public Picture, private std::enable_shared_from_this<RasterPicture>
	{
		public:
			struct GamutTarget
			{
				const Aux::Graphics::Colors::IccProfile &IccProfile;
				Aux::Graphics::Colors::RenderingIntent RenderingIntent;

				inline GamutTarget(const Aux::Graphics::Colors::IccProfile &iccProfile, Aux::Graphics::Colors::RenderingIntent renderingIntent) :
					IccProfile(iccProfile),
					RenderingIntent(renderingIntent)
				{
				}
			};

			virtual boost::qvm::vec<boost::units::quantity<boost::units::si::length>, 2> GetPhysicalSize() const override;

			virtual boost::qvm::vec<Density, 2> GetPixelDensity() const = 0;
			virtual boost::qvm::vec<size_t, 2> GetResolution() const = 0;
			size_t GetPixelCount() const;
			virtual void FillBuffer(Aux::Graphics::Colors::Colora (&buffer)[]) const = 0;

			virtual void FillBuffer(GamutTarget gamutTarget, Aux::Graphics::Colors::Rgba<uint8_t> (&buffer)[]) const;
			virtual void FillBuffer(GamutTarget gamutTarget, Aux::Graphics::Colors::Rgba<uint16_t> (&buffer)[]) const;
			virtual void FillBuffer(GamutTarget gamutTarget, Aux::Graphics::Colors::Rgba<float> (&buffer)[]) const;

			virtual void FillBuffer(GamutTarget gamutTarget, Aux::Graphics::Colors::Rgb<uint8_t> (&buffer)[]) const;
			virtual void FillBuffer(GamutTarget gamutTarget, Aux::Graphics::Colors::Rgb<uint16_t> (&buffer)[]) const;
			virtual void FillBuffer(GamutTarget gamutTarget, Aux::Graphics::Colors::Rgb<float> (&buffer)[]) const;
		private:
			template <typename T>
			void FillBufferImpl(GamutTarget gamutTarget, T (&buffer)[]) const;
	};
}

#endif
