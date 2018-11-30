#ifndef Unicorn_Sdk_Simulator_Viewers_ArCamera_hpp
#define Unicorn_Sdk_Simulator_Viewers_ArCamera_hpp

#include <filesystem>
#include <future>
#include <memory>

#include <opencv2/core.hpp>

#include <Unicorn/Xr/MovableEntity.hpp>

namespace cv
{
	class UMat;
	class VideoCapture;

	namespace ogl
	{
		class Buffer;
		class Texture2D;
	}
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
		class CameraProfile;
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

				enum class Orientation :
					uint8_t
				{
					Identity		= 0,
					_90DegreesCc	= 1,
					_180DegreesCc	= 2,
					_270DegreesCc	= 3,
				};

				ArCamera();

				ArCamera
				(
					const Utils::Text::utf8 &cameraPath,
					const std::filesystem::path &profilePath,
					Orientation orientation = Orientation::Identity
				);

				ArCamera
				(
					const Utils::Text::utf8 &cameraPath,
					std::unique_ptr<detail::CameraProfile> &&profile,
					Orientation orientation = Orientation::Identity
				);

				virtual ~ArCamera() override;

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

				std::unique_ptr<detail::CameraProfile> mProfile;
				// TODO: Use ICC Profile
				std::unique_ptr<cv::VideoCapture> mVideo;
				ColorEncoding mColorEncoding;
				Orientation mOrientation;

				std::function<void(cv::UMat &in, cv::UMat &out)> mCalibrationHandler;
				std::optional<std::vector<cv::Point2f>> mFoundChessboardCorners;

				std::unique_ptr<cv::UMat> mFrameRaw;
				std::unique_ptr<cv::UMat> mFrameBgrDistorted;
				std::unique_ptr<cv::UMat> mFrameBgrUndistorted;
				std::unique_ptr<cv::UMat> mFrameMarked;
				boost::qvm::vec<size_t, 2> mFrameRawSize;
				boost::qvm::vec<size_t, 2> mFrameSize;

				std::shared_ptr<Ogre::Material> mMaterial;
				Ogre::Pass *mMaterialPass0;

				Ogre::TextureUnitState *mTextureColorState;
				std::shared_ptr<Ogre::Texture> mTexture;
				std::unique_ptr<cv::ogl::Texture2D> mTextureCv;
				std::unique_ptr<cv::ogl::Buffer> mBufferCv;
				std::unique_ptr<cv::UMat> mBufferCvMapped;

				Ogre::TextureUnitState *mTextureDepthState;
				std::shared_ptr<Ogre::Texture> mTextureDepth;

				//std::shared_ptr<Xr::detail::Parts::Proxy> mProxy;
				detail::ArOverlay *mOverlay;

				cv::Mat mUndistortMap1;
				cv::Mat mUndistortMap2;

				void SetupOverlay();
				void UpdateUndistortMaps();

				bool Grab();
				bool Retrieve();
		};
	}
}

#endif
