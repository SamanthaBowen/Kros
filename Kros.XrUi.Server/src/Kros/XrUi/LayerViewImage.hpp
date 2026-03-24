/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#ifndef Kros_XrUi_LayerViewImage_hpp
#define Kros_XrUi_LayerViewImage_hpp

#include <Kros/Utils/Geometry/Fov.hpp>
#include <Kros/Utils/Pointers/managed_unique_ptr.hpp>
#include <Kros/Aux/Media/Video/PixelImageEncoding.hpp>

#include "Scenes/Images/ImageHandle.hpp"
#include "Pose.hpp"

namespace Kros::XrUi
{
	//! \brief Holds a rendered image of a Layer for a View of a Viewer, within a LayerFrame.
	class LayerViewImage
	{
		public:
			LayerViewImage();
			LayerViewImage(LayerViewImage &&other);
			LayerViewImage(const Utils::Geometry::Fov &fov, boost::qvm::vec<size_t, 2> resolution, Scenes::ImageHandle image);

			LayerViewImage
			(
				const Pose &pose, const Utils::Geometry::Fov &fov,
				Scenes::ImageHandle image
			);

			LayerViewImage
			(
				const Pose &pose, const Utils::Geometry::Fov &fov,
				boost::qvm::vec<size_t, 2> resolution, Scenes::ImageHandle image
			);

			LayerViewImage
			(
				const Pose &pose, const Utils::Geometry::Fov &fov,
				boost::units::quantity<boost::units::si::length> approximateDepth,
				Scenes::ImageHandle image
			);

			LayerViewImage
			(
				const Pose &pose, const Utils::Geometry::Fov &fov,
				boost::units::quantity<boost::units::si::length> approximateDepth,
				boost::qvm::vec<size_t, 2> resolution, Scenes::ImageHandle image
			);
			
			~LayerViewImage();

			LayerViewImage &operator =(LayerViewImage &&rhs);

			//! \brief Get the pose of the theoretical camera that took this image, relative to the LayerFrame's Space.
			const Pose &GetPose() const;

			const Utils::Geometry::Fov &GetFov() const;

			//! \brief Get the approximate depth from this image's space to the object that each pixel projects.
			boost::units::quantity<boost::units::si::length> GetApproximateDepth() const;

			// TODO: Replace these with Aux::Media::Video::ImageFormat which includes Colorspace/ICC Profile.
			boost::qvm::vec<size_t, 2> GetResolution() const;
			Aux::Media::Video::PixelImageEncoding GetEncoding() const;

			Scenes::ImageHandle GetImage() const;
		private:
			struct Impl;

			std::unique_ptr<Impl> mImpl;
	};
}

#endif
