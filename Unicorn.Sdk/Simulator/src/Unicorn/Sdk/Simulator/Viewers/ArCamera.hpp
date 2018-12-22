#ifndef Unicorn_Sdk_Simulator_Viewers_ArCamera_hpp
#define Unicorn_Sdk_Simulator_Viewers_ArCamera_hpp

#include <filesystem>
#include <future>
#include <memory>

#include <opencv2/core.hpp>
#include <opencv2/videoio.hpp>

#include <Unicorn/Xr/MovableEntity.hpp>

#include "Unicorn/Sdk/Simulator/detail/CameraInfo.hpp"
#include "Unicorn/Sdk/Simulator/detail/InteropTexture.hpp"

namespace cv
{
	class UMat;
}

namespace Ogre
{
	class Material;
	class Texture;
	class PixelBox;
}

namespace Unicorn::Xr::detail::Parts
{
	class Proxy;
}

namespace Unicorn::Sdk::Simulator
{
	namespace detail
	{
		class ArOverlay;
	}

	namespace Viewers
	{
		class ArCameraSet;

		class ArCamera :
			public Xr::MovableEntity
		{
			friend Viewers::ArCameraSet;

			public:
				using Angle = boost::units::quantity<boost::units::si::plane_angle>;
				using Density = decltype(1.0 / std::declval<Angle>());

				using Orientation = detail::CameraOrientation;

				void Update();
				void PrepareForRendering(bool overlayVisible);
			private:
				enum class ColorEncoding :
					uint32_t
				{
					UYVY	= 0x59'56'59'55,
					YUYV	= 0x56'59'55'59,
					MJPG	= 0x47'50'4A'4D,
				};

				ArCameraSet *mCameraSet;
				std::unique_ptr<detail::CameraInfo> mInfo;
				// TODO: Use ICC Profile
				std::unique_ptr<cv::VideoCapture> mVideo;
				ColorEncoding mColorEncoding;

				// TODO: Optionally share raw and distorted to save space.
				std::shared_ptr<cv::UMat> mFrameRaw;
				std::shared_ptr<cv::UMat> mFrameBgrDistorted;
				std::unique_ptr<cv::UMat> mFrameBgrUndistorted;
				std::unique_ptr<cv::UMat> mFrameGray;
				std::unique_ptr<cv::UMat> mFrameMarked;
				boost::qvm::vec<size_t, 2> mFrameRawSize;
				boost::qvm::vec<size_t, 2> mFrameSize;

				std::unique_ptr<cv::UMat> mDisparityRaw;
				std::unique_ptr<cv::UMat> mDisparity;

				std::shared_ptr<Ogre::Material> mMaterial;
				Ogre::Pass *mMaterialPass0;

				Ogre::TextureUnitState *mTextureColorState;
				detail::InteropTexture mTextureColor;

				Ogre::TextureUnitState *mTextureDepthState;
				detail::InteropTexture mTextureDepth;

				//std::shared_ptr<Xr::detail::Parts::Proxy> mProxy;
				detail::ArOverlay *mOverlay;

				cv::Mat mUndistortMap1;
				cv::Mat mUndistortMap2;

				ArCamera
				(
					ArCameraSet *cameraSet,
					const detail::CameraInfo &info
				);

				ArCamera
				(
					ArCameraSet *cameraSet,
					const Utils::Text::utf8 &cameraPath,
					const detail::CameraInfo &info
				);

				void SetupOverlay();
				void UpdateUndistortRectifyMap(cv::InputArray &stereoR = cv::noArray());

				bool Grab();
				bool Retrieve();
		};
	}
}

#endif
