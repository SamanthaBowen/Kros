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

#ifndef Kros_XrUi_View_hpp
#define Kros_XrUi_View_hpp

#include <Kros/Utils/Geometry/Fov.hpp>
#include <Kros/Aux/Media/Video/StereoChannel.hpp>

#include "Geometry/Space.hpp"

namespace Kros::XrUi
{
	class Viewer;

	//! \brief Represents a View of a Viewer (such as the right eye of a headset display).
	class View
	{
		friend Viewer;

		public:
			~View();

			Viewer *GetViewer() const;

			//! \brief Get the stereoscopic video channel identifier (if one is specified) of this view.
			std::optional<Aux::Media::Video::StereoChannel> GetChannel() const;

			//! \brief Get the Space of the theoretical camera that layer images should be taken from.
			const Geometry::Space &GetSpace() const;

			Utils::Geometry::Fov GetFov() const;

			/*!
				\brief Get the aspect ratio of this View's FOV.

				\returns The total horizontal FOV divided by the total vertical FOV.
			*/
			double GetAspectRatio() const;

			/*!
				\brief Get the recommended image resolution.

				The recommended image resolution is analogous to OpenXR's "recommendedImageRect" fields.
			*/
			boost::qvm::vec<size_t, 2> GetRecommendedImageResolution() const;

			size_t GetImageArraySize() const;
			size_t GetImageMipmapCount() const;

			void SetFov(const Utils::Geometry::Fov &fov);
			void SetRecommendedImageResolution(boost::qvm::vec<size_t, 2> recommendedImageResolution);
			void SetRecommendedImageResolution(size_t width, size_t height);
			void SetImageArraySize(size_t arraySize);
			void SetImageMipmapCount(size_t mipmapCount);
		private:
			Viewer *mViewer;
			std::optional<Aux::Media::Video::StereoChannel> mChannel;
			Geometry::Space mSpace;
			Utils::Geometry::Fov mFov;
			boost::qvm::vec<size_t, 2> mImageResolutionRecommended;
			size_t mImageArraySize;
			size_t mImageMipmapCount;

			View(Viewer *viewer, std::optional<Aux::Media::Video::StereoChannel> channel, Geometry::Space space);
	};

	inline View::View(Viewer *viewer, std::optional<Aux::Media::Video::StereoChannel> channel, Geometry::Space space) :
		mViewer(viewer),
		mChannel(channel),
		mSpace(std::move(space)),
		mFov
		(
			Utils::Geometry::Fov::Angle::from_value(0),
			Utils::Geometry::Fov::Angle::from_value(0)
		),
		mImageResolutionRecommended({ 0, 0 }),
		mImageArraySize(1),
		mImageMipmapCount(1)
	{
	}

	inline Viewer *View::GetViewer() const
	{
		return mViewer;
	}

	inline std::optional<Aux::Media::Video::StereoChannel> View::GetChannel() const
	{
		return mChannel;
	}

	inline const Geometry::Space &View::GetSpace() const
	{
		return mSpace;
	}

	inline Utils::Geometry::Fov View::GetFov() const
	{
		return mFov;
	}

	inline void View::SetFov(const Utils::Geometry::Fov &fov)
	{
		mFov = fov;
	}

	inline double View::GetAspectRatio() const
	{
		return mFov.GetAspectRatio();
	}

	inline boost::qvm::vec<size_t, 2> View::GetRecommendedImageResolution() const
	{
		return mImageResolutionRecommended;
	}

	inline void View::SetRecommendedImageResolution(boost::qvm::vec<size_t, 2> recommendedImageResolution)
	{
		mImageResolutionRecommended = recommendedImageResolution;
	}

	inline void View::SetRecommendedImageResolution(size_t width, size_t height)
	{
		SetRecommendedImageResolution(boost::qvm::vec<size_t, 2> { width, height });
	}

	inline size_t View::GetImageArraySize() const
	{
		return mImageArraySize;
	}

	inline void View::SetImageArraySize(size_t arraySize)
	{
		mImageArraySize = arraySize;
	}

	inline size_t View::GetImageMipmapCount() const
	{
		return mImageMipmapCount;
	}

	inline void View::SetImageMipmapCount(size_t mipmapCount)
	{
		mImageMipmapCount = mipmapCount;
	}
}

#include "Viewer.hpp"

#endif
