#ifndef Kros_Aux_Media_Video_Optics_OpticalView_hpp
#define Kros_Aux_Media_Video_Optics_OpticalView_hpp

#include <boost/qvm/quat.hpp>
#include <boost/qvm/vec_operations.hpp>

#include <Kros/Utils/Geometry/Pose.hpp>
#include <Kros/Utils/Geometry/Ray.hpp>

#include "ViewOpticalState.hpp"

namespace Kros::Aux::Media::Video::Optics
{
	//! \brief Represents an optical view relative to the FrameOpticalState.
	class OpticalView
	{
		public:
			using Length = boost::units::quantity<boost::units::si::length>;

			OpticalView(ViewOpticalState intrinsic);
			OpticalView(const Utils::Geometry::Pose &center, ViewOpticalState intrinsic);

			Utils::Geometry::Pose GetCenter() const;
			const ViewOpticalState &GetIntrinsic() const;

			/*!
				\brief Get the ray from the camera to the space points projected at the given image coordinates.

				\param normalizedImageCoordinates The right-hand image coordinates normalized within the range of [-0.5, 0.5].
				\return The projection ray.
			*/
			Utils::Geometry::Ray GetProjectionRay(boost::qvm::vec<double, 2> normalizedImageCoordinates) const;

			/*!
				\brief Get the space point projected at the given image coordinates and normalized depth.

				\param normalizedImageCoordinates The right-hand image coordinates and depth normalized within the range of [-0.5, 0.5].
				\return The projection point.
			*/
			boost::qvm::vec<Length, 3> GetProjectionPoint(boost::qvm::vec<double, 3> normalizedImageCoordinates) const;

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
			// TODO: Make OpticalView a struct and make these public "Center" and "Intrinsic" fields.
			Utils::Geometry::Pose mCenter;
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

	inline Utils::Geometry::Pose OpticalView::GetCenter() const
	{
		return mCenter;
	}

	inline const ViewOpticalState &OpticalView::GetIntrinsic() const
	{
		return mIntrinsic;
	}

	inline Utils::Geometry::Ray OpticalView::GetProjectionRay(boost::qvm::vec<double, 2> normalizedImageCoordinates) const
	{
		return GetIntrinsic().GetProjectionRay(normalizedImageCoordinates).Transformed(GetCenter());
	}

	inline boost::qvm::vec<OpticalView::Length, 3> OpticalView::GetProjectionPoint(boost::qvm::vec<double, 3> normalizedImageCoordinates) const
	{
		return GetIntrinsic().GetProjectionPoint(normalizedImageCoordinates) + GetCenter().Position;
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
		return GetIntrinsic().GetProjectedImageCoordinates(inverse(mCenter.Orientation) * (point - mCenter.Position));
	}
}

#endif
