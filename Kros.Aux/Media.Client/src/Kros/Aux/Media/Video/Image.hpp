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

#ifndef Kros_Aux_Media_Video_Image_hpp
#define Kros_Aux_Media_Video_Image_hpp

#include <boost/flyweight.hpp>
#include <Kros/Utils/array_proxy.hpp>

#include "Kros/Aux/Media/Buffer.hpp"
#include "ImageFormat.hpp"

namespace Kros::Aux::Media::Video
{
	//! \brief Holds video data where each stored pixel within the Image is complete.
	class Image
	{
		public:
			class Plane
			{
				friend class Video::Image;

				public:
					Plane(const Plane& other);
					Plane(Plane&& other);
					Plane(const ImageFormat::PlaneFormat &format);

					Plane &operator =(const Plane& rhs);
					Plane &operator =(Plane&& rhs);

					Buffer Buffer;
			};

			Image(boost::flyweight<ImageFormat> format);

			const boost::flyweight<ImageFormat>& GetFormat() const;
			size_t GetPlaneCount() const;
			Utils::array_proxy<Plane> GetPlanes();
			Utils::array_view<Plane> GetPlanes() const;
			Plane& GetPlane(size_t index);
			const Plane& GetPlane(size_t index) const;
		private:
			boost::flyweight<ImageFormat> mFormat;
			std::vector<Plane> mPlanes;
	};

	inline const boost::flyweight<ImageFormat>& Image::GetFormat() const
	{
		return mFormat;
	}

	inline size_t Image::GetPlaneCount() const
	{
		return mPlanes.size();
	}

	inline Utils::array_proxy<Image::Plane> Image::GetPlanes()
	{
		return Utils::array_proxy<Image::Plane>(mPlanes.data(), mPlanes.size());
	}

	inline Utils::array_view<Image::Plane> Image::GetPlanes() const
	{
		return Utils::array_view<Image::Plane>(mPlanes.data(), mPlanes.size());
	}

	inline Image::Plane& Image::GetPlane(size_t index)
	{
		return mPlanes.at(index);
	}

	inline const Image::Plane& Image::GetPlane(size_t index) const
	{
		return mPlanes.at(index);
	}
}

#endif
