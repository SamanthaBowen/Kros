#ifndef Unicorn_Sdk_Simulator_Viewers_ArCamera_hpp
#define Unicorn_Sdk_Simulator_Viewers_ArCamera_hpp

#include <chrono>
#include <filesystem>
#include <future>
#include <memory>

#include <opencv2/core.hpp>
#include <opencv2/videoio.hpp>

#include <Unicorn/Aux/Media/Video/ImageEncoding.hpp>
#include <Unicorn/Aux/Media/Filters/Gauge.hpp>
#include <Unicorn/Aux/Media/Sources/V4lSource.hpp>

#include <Unicorn/Xr/MovableEntity.hpp>

#include "Unicorn/Sdk/Simulator/CameraInfo.hpp"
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
				using Duration = boost::units::quantity<boost::units::si::time>;

				using Orientation = CameraOrientation;

				const CameraInfo &GetInfo() const;
				const boost::qvm::vec<size_t, 2> &GetResolution() const;

				Duration GetLatency() const;

				void Update();
				void PrepareForRendering(bool overlayVisible);
				void SetProfile(CameraProfile &&profile);
			private:
				ArCameraSet *mCameraSet;
				std::unique_ptr<CameraInfo> mInfo;
				// TODO: Use ICC Profile
				//std::unique_ptr<cv::VideoCapture> mVideo;
				Aux::Media::Sources::V4lSource mVideoSource;
				Aux::Media::Filters::Gauge mVideoPreFilterGauge;
				Aux::Media::Filters::Gauge mVideoPostFilterGauge;
				std::unique_ptr<Aux::Media::InStream> mVideoInput;
				Aux::Media::Video::ImageEncoding mColorEncoding;

				// TODO: Optionally share raw and distorted to save space.
				//std::shared_ptr<cv::UMat> mFrameRaw;
				std::unique_ptr<cv::UMat> mFrameBgrDistorted;
				std::unique_ptr<cv::UMat> mFrameBgrUndistorted;
				std::unique_ptr<cv::UMat> mFrameGray;
				std::unique_ptr<cv::UMat> mFrameMarked;
				boost::qvm::vec<size_t, 2> mFrameRawSize;
				boost::qvm::vec<size_t, 2> mFrameSize;

				//std::unique_ptr<cv::UMat> mDisparityRaw;
				//std::unique_ptr<cv::UMat> mDisparity;

				std::shared_ptr<Ogre::Material> mMaterial;
				Ogre::Pass *mMaterialPass0;

				Ogre::TextureUnitState *mTextureColorState;
				detail::InteropTexture mTextureColor;

				Ogre::TextureUnitState *mTextureDepthState;
				detail::InteropTexture mTextureDepth;

				//std::shared_ptr<Xr::detail::Parts::Proxy> mProxy;
				detail::ArOverlay *mOverlay;

				cv::Matx33d mRectifyMatrix;

				cv::UMat mUndistortMap1;
				cv::UMat mUndistortMap2;

				std::chrono::steady_clock::time_point mLastFrameTargetOutputTimestamp;
				double mFramerateActualInHz;

				ArCamera
				(
					ArCameraSet *cameraSet,
					const CameraInfo &info
				);

				ArCamera
				(
					ArCameraSet *cameraSet,
					const Utils::Text::utf8 &cameraPath,
					const CameraInfo &info
				);

				void SetupOverlay();
				void UpdateOverlay();

				void SetRectifyMatrix(const cv::Matx33d &rectifyMatrix);
				void UpdateUndistortRectifyMap();

				bool Grab();
				bool Retrieve();
		};

		inline const CameraInfo &ArCamera::GetInfo() const
		{
			return *mInfo;
		}

		inline const boost::qvm::vec<size_t, 2> &ArCamera::GetResolution() const
		{
			return mFrameSize;
		}
	}
}

#endif
