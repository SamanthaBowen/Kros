#ifndef Unicorn_Sdk_Simulator_Viewers_Camera_hpp
#define Unicorn_Sdk_Simulator_Viewers_Camera_hpp

#include <future>
#include <memory>
#include <queue>
#include <Unicorn/Xr/MovableEntity.hpp>

#include "Unicorn/Sdk/Simulator/detail/TexturePool.hpp"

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

namespace Unicorn::Sdk::Simulator::Viewers
{
	class ArCamera :
		public Xr::MovableEntity
	{
		public:
			using Angle = boost::units::quantity<boost::units::si::plane_angle>;
			using Density = decltype(1.0 / std::declval<Angle>());

			ArCamera();
			~ArCamera();

			void Grab();
			void Retrieve();
		protected:
			virtual void HandleThemeChanged() override;
		private:
			// TODO: Use ICC Profile
			std::unique_ptr<cv::VideoCapture> mVideo;
			std::unique_ptr<cv::UMat> mFrameYuyv;
			std::unique_ptr<cv::UMat> mFrameBgr;
			boost::qvm::vec<size_t, 2> mFrameSize;
			boost::qvm::vec<Density, 2> mPixelDensity;

			std::shared_ptr<Ogre::Material> mMaterial;
			Ogre::TextureUnitState *mTextureState;
			std::shared_ptr<Ogre::Texture> mTexture;
			std::unique_ptr<cv::ogl::Texture2D> mTextureCv;
			std::unique_ptr<cv::ogl::Buffer> mBufferCv;
			std::unique_ptr<cv::UMat> mBufferCvMapped;

			std::shared_ptr<Xr::detail::Parts::Proxy> mProxy;
	};
}

#endif
