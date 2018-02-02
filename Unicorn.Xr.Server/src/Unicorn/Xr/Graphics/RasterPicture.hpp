#ifndef Unicorn_Xr_Graphics_RasterPicture_hpp
#define Unicorn_Xr_Graphics_RasterPicture_hpp

#include <Unicorn/Aux/Colors/Color.hpp>
#include <Unicorn/Aux/Colors/Rgb.hpp>
#include <Unicorn/Aux/Colors/IccProfile.hpp>
#include <Unicorn/Aux/Colors/RenderingIntent.hpp>

#include "Picture.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Graphics
{
	class RasterPicture :
		public Picture, private std::enable_shared_from_this<RasterPicture>
	{
		public:
			struct GamutTarget
			{
				const Aux::Colors::IccProfile &IccProfile;
				Aux::Colors::RenderingIntent RenderingIntent;

				inline GamutTarget(const Aux::Colors::IccProfile &iccProfile, Aux::Colors::RenderingIntent renderingIntent) :
					IccProfile(iccProfile),
					RenderingIntent(renderingIntent)
				{
				}
			};

			virtual boost::qvm::vec<double, 2> GetPhysicalSize() const override;

			virtual boost::qvm::vec<double, 2> GetPixelDensity() const = 0;
			virtual boost::qvm::vec<size_t, 2> GetResolution() const = 0;
			size_t GetPixelCount() const;
			virtual void FillBuffer(Aux::Colors::Colora (&buffer)[]) const = 0;

			virtual void FillBuffer(GamutTarget gamutTarget, Aux::Colors::Rgba<uint8_t> (&buffer)[]) const;
			virtual void FillBuffer(GamutTarget gamutTarget, Aux::Colors::Rgba<uint16_t> (&buffer)[]) const;
			virtual void FillBuffer(GamutTarget gamutTarget, Aux::Colors::Rgba<float> (&buffer)[]) const;

			virtual void FillBuffer(GamutTarget gamutTarget, Aux::Colors::Rgb<uint8_t> (&buffer)[]) const;
			virtual void FillBuffer(GamutTarget gamutTarget, Aux::Colors::Rgb<uint16_t> (&buffer)[]) const;
			virtual void FillBuffer(GamutTarget gamutTarget, Aux::Colors::Rgb<float> (&buffer)[]) const;
		private:
			template <typename T>
			void FillBufferImpl(GamutTarget gamutTarget, T (&buffer)[]) const;
	};
}
}
}

#endif
