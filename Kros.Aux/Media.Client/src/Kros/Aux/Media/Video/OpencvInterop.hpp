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

#ifndef Kros_Aux_Media_Video_OpencvInterop_hpp
#define Kros_Aux_Media_Video_OpencvInterop_hpp

#include <opencv2/core/mat.hpp>

#include "Subimage.hpp"
#include "MacropixelImageEncoding.hpp"

namespace Kros::Aux::Media::Video
{
	namespace detail
	{
		class OpencvInteropReadonlyMat
		{
			public:
				OpencvInteropReadonlyMat(cv::UMat mat);
				OpencvInteropReadonlyMat(const cv::Mat& mat);

				operator cv::_InputArray() const;
			private:
				cv::UMat mMat;
		};

		inline OpencvInteropReadonlyMat::OpencvInteropReadonlyMat(cv::UMat mat) :
			mMat(std::move(mat))
		{
		}

		inline OpencvInteropReadonlyMat::OpencvInteropReadonlyMat(const cv::Mat& mat) :
			OpencvInteropReadonlyMat(mat.getUMat(cv::ACCESS_READ))
		{
		}

		inline OpencvInteropReadonlyMat::operator cv::_InputArray() const
		{
			return mMat;
		}
	}

	inline detail::OpencvInteropReadonlyMat ToOpencvInputArray(ConstSubimage subimage, size_t planeIndex)
	{
		const auto& image = subimage.GetWholeImage();
		const auto& plane = image.GetPlane(planeIndex);
		const auto dataSlice = subimage.GetPlaneDataSlice(planeIndex);
		auto bufferSliced = dataSlice(plane.Buffer.ToSpan());
		const ImageFormat& imageFormat = image.GetFormat();
		const auto imageResolution = imageFormat.GetResolution();
		const auto imageEncoding = MacropixelImageEncodingInfo::TryGet(imageFormat.GetEncoding()).value();

		const auto step = dataSlice.is_contiguous() ? cv::UMat::AUTO_STEP : dataSlice.segment() + dataSlice.stride();

		return cv::Mat(Y(imageResolution), X(imageResolution), imageEncoding.GetOpencvMatType(), const_cast<std::byte *>((const std::byte *)(bufferSliced.begin())), step);
	}

	inline cv::UMat ToOpencvMat(Subimage subimage, size_t planeIndex)
	{
		auto &image = subimage.GetWholeImage();
		auto &plane = image.GetPlane(planeIndex);
		const auto dataSlice = subimage.GetPlaneDataSlice(planeIndex);
		auto bufferSliced = dataSlice(plane.Buffer.ToSpan());
		const ImageFormat& imageFormat = image.GetFormat();
		const auto imageResolution = imageFormat.GetResolution();
		const auto imageEncoding = MacropixelImageEncodingInfo::TryGet(imageFormat.GetEncoding()).value();

		const auto step = dataSlice.is_contiguous() ? cv::UMat::AUTO_STEP : dataSlice.segment() + dataSlice.stride();

		return
			cv::Mat(Y(imageResolution), X(imageResolution), imageEncoding.GetOpencvMatType(), (std::byte *)(bufferSliced.begin()), step).getUMat(cv::ACCESS_RW);
	}
}

#endif
