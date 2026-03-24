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

#ifndef Kros_Aux_Media_Video_Optics_ViewOpticalState_hpp
#define Kros_Aux_Media_Video_Optics_ViewOpticalState_hpp

#include <filesystem>
#include <optional>
#include <boost/qvm/vec.hpp>
#include <boost/units/systems/si/length.hpp>
#include <Kros/Utils/Geometry/Fov.hpp>
#include <Kros/Utils/Geometry/Ray.hpp>

#include "Projection.hpp"
#include "LensDistortion.hpp"

namespace Kros::Aux::Media::Video::Optics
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
				std::optional<boost::qvm::vec<Length, 2>> sensorSize
			);

			static ViewOpticalState GetRectilinearState
			(
				boost::qvm::vec<double, 2> focalLengthBySensorSize,
				boost::qvm::vec<double, 2> principalOffsetBySensorSize,
				Length focalLength
			);

			static ViewOpticalState GetRectilinearState
			(
				boost::qvm::vec<double, 2> focalLengthBySensorSize,
				boost::qvm::vec<double, 2> principalOffsetBySensorSize,
				std::optional<LensDistortion> lensDistortion
			);

			static ViewOpticalState GetRectilinearState
			(
				boost::qvm::vec<double, 2> focalLengthBySensorSize,
				boost::qvm::vec<double, 2> principalOffsetBySensorSize,
				std::optional<boost::qvm::vec<Length, 2>> sensorSize,
				std::optional<LensDistortion> lensDistortion
			);

			static ViewOpticalState GetRectilinearState
			(
				boost::qvm::vec<double, 2> focalLengthBySensorSize,
				boost::qvm::vec<double, 2> principalOffsetBySensorSize,
				Length focalLength,
				std::optional<LensDistortion> lensDistortion
			);

			static ViewOpticalState GetFallbackRectilinearState();

			ViewOpticalState
			(
				boost::qvm::vec<double, 2> focalLengthBySensorSize,
				boost::qvm::vec<double, 2> principalOffsetBySensorSize,
				Projection projection,
				std::optional<boost::qvm::vec<Length, 2>> sensorSize
			);

			ViewOpticalState
			(
				boost::qvm::vec<double, 2> focalLengthBySensorSize,
				boost::qvm::vec<double, 2> principalOffsetBySensorSize,
				Projection projection,
				std::optional<boost::qvm::vec<Length, 2>> sensorSize,
				std::optional<LensDistortion> lensDistortion
			);

			ViewOpticalState
			(
				boost::qvm::vec<double, 2> focalLengthBySensorSize,
				boost::qvm::vec<double, 2> principalOffsetBySensorSize,
				Projection projection,
				Length focalLength
			);

			ViewOpticalState
			(
				boost::qvm::vec<double, 2> focalLengthBySensorSize,
				boost::qvm::vec<double, 2> principalOffsetBySensorSize,
				Projection projection,
				Length focalLength,
				std::optional<LensDistortion> lensDistortion
			);

			ViewOpticalState GetWithoutDistortion() const;

			/*!
				\brief Get a copy of this state with a set focal length. Focal length must not already be set.
			*/
			ViewOpticalState GetWithFocalLength(Length focalLength) const&;

			/*!
				\brief Get a copy of this state with a set focal length. Focal length must not already be set.
			*/
			ViewOpticalState GetWithFocalLength(Length focalLength) &&;

			boost::qvm::vec<double, 2> GetFocalLengthsBySensorSize() const;
			boost::qvm::vec<double, 2> GetPrincipalOffsetBySensorSize() const;
			Projection GetProjection() const;
			Utils::Geometry::Fov GetFov() const;
			const std::optional<LensDistortion> &GetLensDistortion() const;

			std::optional<boost::qvm::vec<Length, 2>> GetSensorSize() const;
			std::optional<Length> GetFocalLength() const;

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
			boost::qvm::vec<double, 2> mFocalLengthsBySensorSize;
			boost::qvm::vec<double, 2> mPrincipalOffsetBySensorSize;
			Projection mProjection;

			std::optional<boost::qvm::vec<Length, 2>> mSensorSize;

			std::optional<LensDistortion> mLensDistortion;
	};

	inline ViewOpticalState ViewOpticalState::GetWithoutDistortion() const
	{
		return
			ViewOpticalState
			(
				mFocalLengthsBySensorSize,
				mPrincipalOffsetBySensorSize,
				mProjection,
				mSensorSize
			);
	}

	inline ViewOpticalState ViewOpticalState::GetWithFocalLength(Length focalLength) const&
	{
		if (GetFocalLength())
			throw std::logic_error("View Optical State already has a set focal length.");

		return
			ViewOpticalState
			(
				mFocalLengthsBySensorSize,
				mPrincipalOffsetBySensorSize,
				mProjection,
				focalLength,
				mLensDistortion
			);
	}

	inline ViewOpticalState ViewOpticalState::GetWithFocalLength(Length focalLength) &&
	{
		if (GetFocalLength())
			throw std::logic_error("View Optical State already has a set focal length.");

		return
			ViewOpticalState
			(
				mFocalLengthsBySensorSize,
				mPrincipalOffsetBySensorSize,
				mProjection,
				focalLength,
				std::move(mLensDistortion)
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
