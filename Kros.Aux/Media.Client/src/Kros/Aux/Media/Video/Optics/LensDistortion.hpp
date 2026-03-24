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

#ifndef Kros_Aux_Media_Video_Optics_LensDistortion_hpp
#define Kros_Aux_Media_Video_Optics_LensDistortion_hpp

#include <vector>
#include <boost/qvm/vec.hpp>
#include <boost/qvm/vec_operations.hpp>
#include <boost/units/systems/si/plane_angle.hpp>

#include "LensRadialDistortion.hpp"
#include "LensThinPrismDistortion.hpp"

namespace Kros::Aux::Media::Video::Optics
{
	/*!
		\brief Represents the distortion of a lens due to imperfections.

		This should not be confused with intentional non-rectilinear projections (such as what fisheye lenses use).
	*/
	class LensDistortion
	{
		public:
			using Angle = boost::units::quantity<boost::units::si::plane_angle>;

			LensDistortion(LensRadialDistortion &&radial);
			LensDistortion(LensRadialDistortion &&radial, boost::qvm::vec<double, 2> tangential);
			LensDistortion(LensRadialDistortion &&radial, boost::qvm::vec<double, 2> tangential, LensThinPrismDistortion &&thinPrism);

			LensDistortion
			(
				LensRadialDistortion &&radial,
				boost::qvm::vec<double, 2> tangential,
				LensThinPrismDistortion &&thinPrism,
				boost::qvm::vec<Angle, 2> tilt
			);

			const LensRadialDistortion &GetRadial() const;
			boost::qvm::vec<double, 2> GetTangential() const;
			const LensThinPrismDistortion &GetThinPrism() const;
			boost::qvm::vec<Angle, 2> GetTilt() const;

			/*!
				\brief Get the distorted image coordinates from undistorted coordinates.

				\param undistorted The undistorted image coordinates normalized within the range of [-0.5, 0.5].
				\return The distorted image coordinates normalized within the range of [-0.5, 0.5].
			*/
			// TODO: boost::qvm::vec<double, 2> DistortImageCoordinates(boost::qvm::vec<double, 2> undistorted, ImageCenter?) const;

			/*!
				\brief Get the undistorted image coordinates from distorted coordinates.

				\param undistorted The distorted image coordinates normalized within the range of [-0.5, 0.5].
				\return The undistorted image coordinates normalized within the range of [-0.5, 0.5].
			*/
			// TODO: boost::qvm::vec<double, 2> UndistortImageCoordinates(boost::qvm::vec<double, 2> undistorted, ImageCenter?) const;
		private:
			LensRadialDistortion mRadial;
			boost::qvm::vec<double, 2> mTangential;
			LensThinPrismDistortion mThinPrism;
			boost::qvm::vec<Angle, 2> mTilt;
	};

	inline LensDistortion::LensDistortion(LensRadialDistortion &&radial) :
		LensDistortion(std::move(radial), boost::qvm::zero_vec<double, 2>())
	{
	}

	inline LensDistortion::LensDistortion(LensRadialDistortion &&radial, boost::qvm::vec<double, 2> tangential) :
		mRadial(std::move(radial)),
		mTangential(tangential),
		mThinPrism(),
		mTilt(boost::qvm::vec<Angle, 2> { Angle::from_value(0), Angle::from_value(0) })
	{
	}

	inline LensDistortion::LensDistortion
	(
		LensRadialDistortion &&radial, boost::qvm::vec<double, 2> tangential, LensThinPrismDistortion &&thinPrism
	) :
		LensDistortion
		(
			std::move(radial), tangential, std::move(thinPrism),
			boost::qvm::vec<Angle, 2> { Angle::from_value(0), Angle::from_value(0) }
		)
	{
	}

	inline LensDistortion::LensDistortion
	(
		LensRadialDistortion &&radial,
		boost::qvm::vec<double, 2> tangential,
		LensThinPrismDistortion &&thinPrism,
		boost::qvm::vec<Angle, 2> tilt
	) :
		mRadial(std::move(radial)),
		mTangential(tangential),
		mThinPrism(std::move(thinPrism)),
		mTilt(tilt)
	{
	}

	inline const LensRadialDistortion &LensDistortion::GetRadial() const
	{
		return mRadial;
	}

	inline boost::qvm::vec<double, 2> LensDistortion::GetTangential() const
	{
		return mTangential;
	}

	inline const LensThinPrismDistortion &LensDistortion::GetThinPrism() const
	{
		return mThinPrism;
	}

	inline boost::qvm::vec<LensDistortion::Angle, 2> LensDistortion::GetTilt() const
	{
		return mTilt;
	}
}

#endif
