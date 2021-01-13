#include "InteropTexture.hpp"

#include <opencv2/core/opengl.hpp>
#include <OgreGL3PlusTexture.h>

using namespace std;
using namespace Unicorn::Sdk::Simulator::detail;

InteropTexture::InteropTexture() :
	mOgreTexture(nullptr),
	mOglTexture(nullptr),
	mOglBuffer(nullptr),
	mOcvMat(nullptr)
{
}

InteropTexture::InteropTexture(InteropTexture &&obj) :
	mOgreTexture(exchange(obj.mOgreTexture, nullptr)),
	mOglTexture(exchange(obj.mOglTexture, nullptr)),
	mOglBuffer(exchange(obj.mOglBuffer, nullptr)),
	mOcvMat(exchange(obj.mOcvMat, nullptr))
{
}

InteropTexture::InteropTexture(shared_ptr<Ogre::Texture> &&ogreTexture) :
	mOgreTexture(move(ogreTexture))
{
	cv::ogl::Texture2D::Format oglFormat;
	int ocvType;

	switch (mOgreTexture->getFormat())
	{
		case Ogre::PF_BYTE_BGR:
			oglFormat = cv::ogl::Texture2D::Format::RGB;
			ocvType = CV_8UC3;
			break;
		case Ogre::PF_FLOAT32_R:
			oglFormat = cv::ogl::Texture2D::Format::DEPTH_COMPONENT;
			ocvType = CV_32FC1;
			break;
		default:
			throw invalid_argument("Texture format not supported.");
	}

	if (const auto textureOgl = dynamic_pointer_cast<Ogre::GL3PlusTexture>(mOgreTexture))
	{
		mOglTexture =
			make_unique<cv::ogl::Texture2D>
			(
				cv::Size(mOgreTexture->getWidth(), mOgreTexture->getHeight()),
				oglFormat,
				textureOgl->getGLID(),
				false
			);

		mOglBuffer =
			make_unique<cv::ogl::Buffer>
			(
				cv::Size(mOgreTexture->getWidth(), mOgreTexture->getHeight()),
				ocvType,
				cv::ogl::Buffer::Target::PIXEL_UNPACK_BUFFER,
				true
			);

		mOcvMat = make_unique<cv::UMat>();
		*mOcvMat = cv::ogl::mapGLBuffer(*mOglBuffer, cv::AccessFlag::ACCESS_WRITE);
	}
	else
		throw runtime_error("Unicorn Simulator must be started using OpenGL 3+.");
}

InteropTexture::~InteropTexture()
{
	if (mOcvMat)
		cv::ogl::unmapGLBuffer(*mOcvMat);
}

InteropTexture &InteropTexture::operator =(InteropTexture &&rhs)
{
	mOgreTexture = exchange(rhs.mOgreTexture, nullptr);
	mOglTexture = exchange(rhs.mOglTexture, nullptr);
	mOglBuffer = exchange(rhs.mOglBuffer, nullptr);
	mOcvMat = exchange(rhs.mOcvMat, nullptr);

	return *this;
}

void InteropTexture::CopyOpencvToOgre()
{
	mOglTexture->copyFrom(*mOglBuffer);
}
