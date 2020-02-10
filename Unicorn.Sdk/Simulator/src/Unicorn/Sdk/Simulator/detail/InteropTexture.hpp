#ifndef Unicorn_Sdk_Simulator_detail_InteropTexture_hpp
#define Unicorn_Sdk_Simulator_detail_InteropTexture_hpp

#include <OgreTexture.h>
#include <opencv2/core.hpp>

namespace cv
{
	class UMat;

	namespace ogl
	{
		class Buffer;
		class Texture2D;
	}
}

namespace Unicorn::Sdk::Simulator::detail
{
	class InteropTexture
	{
		public:
			InteropTexture();
			InteropTexture(InteropTexture &&obj);
			InteropTexture(std::shared_ptr<Ogre::Texture> &&ogreTexture);

			InteropTexture(const InteropTexture &obj) = delete;

			~InteropTexture();

			explicit operator bool() const;

			InteropTexture &operator =(InteropTexture &&rhs);

			const std::shared_ptr<Ogre::Texture> &GetOgreTexture() const;
			cv::UMat &GetOpencvUMat();

			void CopyOpencvToOgre();
		private:
			std::shared_ptr<Ogre::Texture> mOgreTexture;
			std::unique_ptr<cv::ogl::Texture2D> mOglTexture;
			std::unique_ptr<cv::ogl::Buffer> mOglBuffer;
			std::unique_ptr<cv::UMat> mOcvMat;
	};

	inline InteropTexture::operator bool() const
	{
		return bool(mOgreTexture);
	}

	inline const std::shared_ptr<Ogre::Texture> &InteropTexture::GetOgreTexture() const
	{
		return mOgreTexture;
	}

	inline cv::UMat &InteropTexture::GetOpencvUMat()
	{
		return *mOcvMat;
	}
}

#endif
