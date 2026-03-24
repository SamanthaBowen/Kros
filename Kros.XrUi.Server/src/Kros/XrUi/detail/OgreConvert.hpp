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

#ifndef Kros_XrUi_detail_OgreConvert_hpp
#define Kros_XrUi_detail_OgreConvert_hpp

#include <boost/qvm/mat_access.hpp>
#include <OgreMatrix4.h>
#include <Kros/XrUi/Pose.hpp>

namespace Kros::XrUi::detail
{
	inline Ogre::Vector3 ToOgre(const boost::qvm::vec<Kros::XrUi::Pose::Length, 3> &v)
	{
		return
			{
				Ogre::Real(X(v) / boost::units::si::meters),
				Ogre::Real(Y(v) / boost::units::si::meters),
				Ogre::Real(Z(v) / boost::units::si::meters)
			};
	}
	
	inline Ogre::Quaternion ToOgre(boost::qvm::quat<double> q)
	{
		return Ogre::Quaternion(Ogre::Real(S(q)), Ogre::Real(X(q)), Ogre::Real(Y(q)), Ogre::Real(Z(q)));
	}
	
	inline Ogre::Affine3 ToOgreAffine(const XrUi::Pose &pose)
	{
		return Ogre::Affine3(ToOgre(pose.Position), ToOgre(pose.Orientation));
	}

	inline Ogre::Vector2 ToOgre(boost::qvm::vec<double, 2> boostQvm)
	{
		return Ogre::Vector2(X(boostQvm), Y(boostQvm));
	}

	inline Ogre::Vector3 ToOgre(boost::qvm::vec<double, 3> boostQvm)
	{
		return Ogre::Vector3(X(boostQvm), Y(boostQvm), Z(boostQvm));
	}

	inline Ogre::Matrix4 ToOgre(const boost::qvm::mat<double, 4, 4> &boostQvm)
	{
		return
			Ogre::Matrix4
			(
				A00(boostQvm), A01(boostQvm), A02(boostQvm), A03(boostQvm),
				A10(boostQvm), A11(boostQvm), A12(boostQvm), A13(boostQvm),
				A20(boostQvm), A21(boostQvm), A22(boostQvm), A23(boostQvm),
				A30(boostQvm), A31(boostQvm), A32(boostQvm), A33(boostQvm)
			);
	}

	inline Ogre::Affine3 ToOgre(const boost::qvm::mat<double, 3, 4> &boostQvm)
	{
		return
			Ogre::Affine3
			(
				A00(boostQvm), A01(boostQvm), A02(boostQvm), A03(boostQvm),
				A10(boostQvm), A11(boostQvm), A12(boostQvm), A13(boostQvm),
				A20(boostQvm), A21(boostQvm), A22(boostQvm), A23(boostQvm)
			);
	}
	
	inline boost::qvm::quat<double> ToBoostQvm(const Ogre::Quaternion &orientation)
	{
		return { orientation.w, orientation.x, orientation.y, orientation.z };
	}

	inline XrUi::Pose ToXrPose(const Ogre::Vector3 &position, const Ogre::Quaternion &orientation)
	{
		auto pose =
			XrUi::Pose
			(
				{
					position.x * boost::units::si::meters,
					position.y * boost::units::si::meters,
					position.z * boost::units::si::meters
				},
				ToBoostQvm(orientation)
			);

		normalize(pose.Orientation);

		return pose;
	}

	inline XrUi::Pose ToXrPose(const Ogre::Affine3 &ogre)
	{
		return ToXrPose(ogre.getTrans(), ogre.extractQuaternion());
	}

	inline XrUi::Pose ToXrPose(const Ogre::Matrix4 &ogre)
	{
		return ToXrPose(ogre.getTrans(), ogre.extractQuaternion());
	}
}

#endif
