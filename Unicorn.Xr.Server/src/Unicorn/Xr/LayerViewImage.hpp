#ifndef Unicorn_Xr_LayerViewImage_hpp
#define Unicorn_Xr_LayerViewImage_hpp

#include <Unicorn/Utils/Geometry/Fov.hpp>
#include <Unicorn/Utils/Pointers/managed_unique_ptr.hpp>
#include <Unicorn/Aux/Media/Video/PixelImageEncoding.hpp>
#include <OgreGL3PlusTexture.h>

#include "Pose.hpp"

namespace Unicorn::Xr
{
	class LayerViewImage
	{
		public:
			LayerViewImage();
			LayerViewImage(LayerViewImage &&other);
			LayerViewImage(const Utils::Geometry::Fov &fov, boost::qvm::vec<size_t, 2> resolution, Utils::managed_unique_ptr<Ogre::GL3PlusTexture> texture);

			LayerViewImage
			(
				const Pose &pose, const Utils::Geometry::Fov &fov,
				Utils::managed_unique_ptr<Ogre::GL3PlusTexture> texture
			);

			LayerViewImage
			(
				const Pose &pose, const Utils::Geometry::Fov &fov,
				boost::qvm::vec<size_t, 2> resolution, Utils::managed_unique_ptr<Ogre::GL3PlusTexture> texture
			);
			
			~LayerViewImage();

			LayerViewImage &operator =(LayerViewImage &&rhs);

			const Pose &GetPose() const;
			const Utils::Geometry::Fov &GetFov() const;
			boost::qvm::vec<size_t, 2> GetResolution() const;
			Aux::Media::Video::PixelImageEncoding GetEncoding() const;
			std::shared_ptr<Ogre::GL3PlusTexture> GetTexture() const;
		private:
			struct Impl;

			std::unique_ptr<Impl> mImpl;
	};
}

#endif
