#ifndef Kros_XrUi_Scenes_TextureTransform_hpp
#define Kros_XrUi_Scenes_TextureTransform_hpp

#include <boost/qvm/mat.hpp>
#include <boost/qvm/mat_operations.hpp>

namespace Kros::XrUi::Scenes
{
	class TextureTransform
	{
		public:
			static TextureTransform FromCoordinateTransform(const boost::qvm::mat<double, 4, 4> &coordinateTransform);
			static TextureTransform FromImageTransform(const boost::qvm::mat<double, 4, 4> &imageTransform);

			TextureTransform();

			const boost::qvm::mat<double, 4, 4>& GetCoordinateTransform() const;
			boost::qvm::mat<double, 4, 4>& GetCoordinateTransform();
		private:
			boost::qvm::mat<double, 4, 4> mCoordinateTransform;

			explicit TextureTransform(const boost::qvm::mat<double, 4, 4> &coordinateTransform);
	};

	inline TextureTransform TextureTransform::FromCoordinateTransform(const boost::qvm::mat<double, 4, 4> &coordinateTransform)
	{
		return TextureTransform(coordinateTransform);
	}

	inline TextureTransform TextureTransform::FromImageTransform(const boost::qvm::mat<double, 4, 4> &imageTransform)
	{
		return FromCoordinateTransform(boost::qvm::inverse(imageTransform));
	}

	inline TextureTransform::TextureTransform() :
		mCoordinateTransform(boost::qvm::identity_mat<double, 4>())
	{
	}

	inline TextureTransform::TextureTransform(const boost::qvm::mat<double, 4, 4> &coordinateTransform) :
		mCoordinateTransform(coordinateTransform)
	{
	}

	inline const boost::qvm::mat<double, 4, 4>& TextureTransform::GetCoordinateTransform() const
	{
		return mCoordinateTransform;
	}

	inline boost::qvm::mat<double, 4, 4>& TextureTransform::GetCoordinateTransform()
	{
		return mCoordinateTransform;
	}
}

#endif
