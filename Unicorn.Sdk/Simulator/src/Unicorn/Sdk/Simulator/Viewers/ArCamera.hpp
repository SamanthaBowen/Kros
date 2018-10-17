#ifndef Unicorn_Sdk_Simulator_Viewers_Camera_hpp
#define Unicorn_Sdk_Simulator_Viewers_Camera_hpp

#include <filesystem>
#include <future>
#include <memory>
#include <Unicorn/Xr/MovableEntity.hpp>

namespace cv
{
	class Mat;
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
		class ArCamera :
			public Xr::MovableEntity
		{
			public:
				using Angle = boost::units::quantity<boost::units::si::plane_angle>;
				using Density = decltype(1.0 / std::declval<Angle>());

				ArCamera(const std::filesystem::path &profilePath);
				ArCamera(std::unique_ptr<detail::CameraProfile> &&profile);
				~ArCamera();

				void Retrieve();
			protected:
				virtual void HandleThemeChanged() override;
			private:
				std::unique_ptr<detail::CameraProfile> mProfile;

				// TODO: Use ICC Profile
				std::unique_ptr<cv::VideoCapture> mVideo;
				std::unique_ptr<cv::UMat> mFrameYuyv;
				std::unique_ptr<cv::UMat> mFrameBgr;
				boost::qvm::vec<size_t, 2> mFrameSize;
				boost::qvm::vec<Angle, 2> mFov;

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

				std::future<bool> mGrabFuture;

				void SetFov(const boost::qvm::vec<Angle, 2> &fov);
				bool Grab();
		};
	}
}

#endif
