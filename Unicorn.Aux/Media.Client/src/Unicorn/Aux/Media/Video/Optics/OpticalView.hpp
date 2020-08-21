#ifndef Unicorn_Aux_Media_Video_Optics_OpticalView_hpp
#define Unicorn_Aux_Media_Video_Optics_OpticalView_hpp

#include <boost/qvm/quat.hpp>
#include <Unicorn/Utils/Geometry/Pose.hpp>

#include "ViewOpticalState.hpp"

namespace Unicorn::Aux::Media::Video::Optics
{
	class OpticalView
	{
		public:
			OpticalView(ViewOpticalState intrinsic);
			OpticalView(const Utils::Geometry::Pose &center, ViewOpticalState intrinsic);
			OpticalView(const std::optional<Utils::Geometry::Pose> &center, ViewOpticalState intrinsic);

			std::optional<Utils::Geometry::Pose> GetCenter() const;
			const ViewOpticalState &GetIntrinsic() const;
		private:
			std::optional<Utils::Geometry::Pose> mCenter;
			ViewOpticalState mIntrinsic;
	};

	inline OpticalView::OpticalView(ViewOpticalState intrinsic) :
		mIntrinsic(std::move(intrinsic))
	{
	}

	inline OpticalView::OpticalView(const Utils::Geometry::Pose &center, ViewOpticalState intrinsic) :
		mCenter(center),
		mIntrinsic(std::move(intrinsic))
	{
	}

	inline OpticalView::OpticalView(const std::optional<Utils::Geometry::Pose> &center, ViewOpticalState intrinsic) :
		mCenter(center),
		mIntrinsic(std::move(intrinsic))
	{
	}

	inline std::optional<Utils::Geometry::Pose> OpticalView::GetCenter() const
	{
		return mCenter;
	}

	inline const ViewOpticalState &OpticalView::GetIntrinsic() const
	{
		return mIntrinsic;
	}
}

#endif
