#ifndef Unicorn_Aux_Media_Video_Optics_OpticalView_hpp
#define Unicorn_Aux_Media_Video_Optics_OpticalView_hpp

#include <boost/qvm/quat.hpp>
#include <Unicorn/Utils/Geometry/Pose.hpp>
#include <Unicorn/Utils/Geometry/Ray.hpp>

#include "ViewOpticalState.hpp"

namespace Unicorn::Aux::Media::Video::Optics
{
	//! \brief Represents an optical view relative to the FrameOpticalState.
	class OpticalView
	{
		public:
			OpticalView(ViewOpticalState intrinsic);
			OpticalView(const Utils::Geometry::Pose &center, ViewOpticalState intrinsic);
			OpticalView(const std::optional<Utils::Geometry::Pose> &center, ViewOpticalState intrinsic);

			std::optional<Utils::Geometry::Pose> GetCenter() const;
			const ViewOpticalState &GetIntrinsic() const;

			/*!
				\brief Get the ray from the camera to the space points projected at the given image coordinates.

				\param normalizedImageCoordinates The right-hand image coordinates normalized within the range of [-0.5, 0.5].
				\return The projection ray.
			*/
			Utils::Geometry::Ray GetProjectionRay(boost::qvm::vec<double, 2> normalizedImageCoordinates) const;

			/*!
				\brief Get the ray from the camera to the space points projected at the given image coordinates.

				\param normalizedImageX The image X coordinate normalized within the range of [-0.5, 0.5].
				\param normalizedImageY The image Y coordinate normalized within the range of [-0.5, 0.5], where up is positive.
				\return The projection ray.
			*/
			Utils::Geometry::Ray GetProjectionRay(double normalizedImageX, double normalizedImageY) const;

			/*!
				\brief Get the projected image coordinates of the point in space.

				\return The image coordinates normalized within the range of [-0.5, 0.5].
			*/
			boost::qvm::vec<double, 2> GetProjectedImageCoordinates
			(
				boost::qvm::vec<boost::units::quantity<boost::units::si::length>, 3> point
			) const;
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

	inline Utils::Geometry::Ray OpticalView::GetProjectionRay(boost::qvm::vec<double, 2> normalizedImageCoordinates) const
	{
		return GetIntrinsic().GetProjectionRay(normalizedImageCoordinates).Transformed(GetCenter().value());
	}

	inline Utils::Geometry::Ray OpticalView::GetProjectionRay(double normalizedImageX, double normalizedImageY) const
	{
		return GetProjectionRay(boost::qvm::vec<double, 2> { normalizedImageX, normalizedImageY });
	}

	inline boost::qvm::vec<double, 2> OpticalView::GetProjectedImageCoordinates
	(
		boost::qvm::vec<boost::units::quantity<boost::units::si::length>, 3> point
	) const
	{
		const auto center = GetCenter().value();

		return GetIntrinsic().GetProjectedImageCoordinates(inverse(center.Orientation) * (point - center.Position));
	}
}

#endif
