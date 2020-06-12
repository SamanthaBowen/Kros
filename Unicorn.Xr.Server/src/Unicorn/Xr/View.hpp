#ifndef Unicorn_Xr_View_hpp
#define Unicorn_Xr_View_hpp

#include <Unicorn/Aux/Media/Video/StereoChannel.hpp>

#include "Geometry/Fov.hpp"
#include "Geometry/Space.hpp"

namespace Unicorn::Xr
{
	class Viewer;

	class View
	{
		friend Viewer;

		public:
			~View() = default;

			Viewer *GetViewer() const;
			std::optional<Aux::Media::Video::StereoChannel> GetChannel() const;
			const Geometry::Space &GetSpace() const;
			Geometry::Fov GetFov() const;

			void SetFov(const Geometry::Fov &fov);
		private:
			Viewer *mViewer;
			std::optional<Aux::Media::Video::StereoChannel> mChannel;
			Geometry::Space mSpace;
			Geometry::Fov mFov;

			View(Viewer *viewer, std::optional<Aux::Media::Video::StereoChannel> channel, Geometry::Space space);
	};

	inline View::View(Viewer *viewer, std::optional<Aux::Media::Video::StereoChannel> channel, Geometry::Space space) :
		mViewer(viewer),
		mChannel(channel),
		mSpace(std::move(space)),
		mFov
		(
			Geometry::Fov::Angle::from_value(0),
			Geometry::Fov::Angle::from_value(0)
		)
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

	inline Geometry::Fov View::GetFov() const
	{
		return mFov;
	}

	inline void View::SetFov(const Geometry::Fov &fov)
	{
		mFov = fov;
	}
}

#include "Viewer.hpp"

#endif
