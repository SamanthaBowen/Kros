#ifndef Unicorn_Aux_Media_Video_Optics_ViewOpticalState_hpp
#define Unicorn_Aux_Media_Video_Optics_ViewOpticalState_hpp

#include <filesystem>
#include <optional>
#include <boost/qvm/vec.hpp>
#include <boost/units/systems/si/length.hpp>
#include <Unicorn/Utils/Geometry/Fov.hpp>
#include <Unicorn/Utils/Geometry/Ray.hpp>

#include "Projection.hpp"
#include "LensDistortion.hpp"

namespace Unicorn::Aux::Media::Video::Optics
{
	// TODO: Rename to ViewIntrinsicOpticState?
	//! \brief Represents the intrinsic optical state of the OpticalView.
	class ViewOpticalState
	{
		public:
			using Length = boost::units::quantity<boost::units::si::length>;

			static ViewOpticalState FromOpencvCalibrationFile(const std::filesystem::path &filePath);

			static ViewOpticalState GetRectilinearState
			(
				boost::qvm::vec<double, 2> focalLengthBySensorSize,
				boost::qvm::vec<double, 2> principalOffsetBySensorSize
			);

			static ViewOpticalState GetRectilinearState
			(
				boost::qvm::vec<double, 2> focalLengthBySensorSize,
				boost::qvm::vec<double, 2> principalOffsetBySensorSize,
				std::optional<LensDistortion> lensDistortion
			);

			static ViewOpticalState GetFallbackRectilinearState();

			ViewOpticalState
			(
				boost::qvm::vec<double, 2> focalLengthBySensorSize,
				boost::qvm::vec<double, 2> principalOffsetBySensorSize,
				Projection projection
			);

			ViewOpticalState
			(
				boost::qvm::vec<double, 2> focalLengthBySensorSize,
				boost::qvm::vec<double, 2> principalOffsetBySensorSize,
				Projection projection,
				std::optional<LensDistortion> lensDistortion
			);

			ViewOpticalState GetWithoutDistortion() const;

			boost::qvm::vec<double, 2> GetFocalLengthsBySensorSize() const;
			boost::qvm::vec<double, 2> GetPrincipalOffsetBySensorSize() const;
			Projection GetProjection() const;
			Utils::Geometry::Fov GetFov() const;
			const std::optional<LensDistortion> &GetLensDistortion() const;

			std::optional<boost::qvm::vec<Length, 2>> GetSensorSize() const;

			/*!
				\brief Get the ray from the camera to the space points projected at the given image coordinates.

				\param normalizedImageCoordinates The image coordinates normalized within the range of [-0.5, 0.5].
				\return The projection ray.
			*/
			Utils::Geometry::Ray GetProjectionRay(boost::qvm::vec<double, 2> normalizedImageCoordinates) const;

			/*!
				\brief Get the projected image coordinates of the point in space.

				\return The image coordinates normalized within the range of [-0.5, 0.5].
			*/
			boost::qvm::vec<double, 2> GetProjectedImageCoordinates
			(
				boost::qvm::vec<boost::units::quantity<boost::units::si::length>, 3> point
			) const;
		private:
			std::optional<boost::qvm::vec<Length, 2>> mSensorSize;
			boost::qvm::vec<double, 2> mFocalLengthsBySensorSize;
			boost::qvm::vec<double, 2> mPrincipalOffsetBySensorSize;
			Projection mProjection;
			std::optional<LensDistortion> mLensDistortion;
	};

	inline ViewOpticalState ViewOpticalState::GetWithoutDistortion() const
	{
		// TODO: What if mSensorSize is filled?

		return
			ViewOpticalState
			(
				mFocalLengthsBySensorSize,
				mPrincipalOffsetBySensorSize,
				mProjection
			);
	}

	inline boost::qvm::vec<double, 2> ViewOpticalState::GetFocalLengthsBySensorSize() const
	{
		return mFocalLengthsBySensorSize;
	}

	inline boost::qvm::vec<double, 2> ViewOpticalState::GetPrincipalOffsetBySensorSize() const
	{
		return mPrincipalOffsetBySensorSize;
	}

	inline Projection ViewOpticalState::GetProjection() const
	{
		return mProjection;
	}

	inline const std::optional<LensDistortion> &ViewOpticalState::GetLensDistortion() const
	{
		return mLensDistortion;
	}

	inline std::optional<boost::qvm::vec<ViewOpticalState::Length, 2>> ViewOpticalState::GetSensorSize() const
	{
		return mSensorSize;
	}
}

#endif
