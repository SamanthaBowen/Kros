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

#ifndef Kros_XrUi_Scenes_Renderers_detail_OgreClassic_Interop_hpp
#define Kros_XrUi_Scenes_Renderers_detail_OgreClassic_Interop_hpp

#include <boost/qvm/vec_access.hpp>
#include <Ogre.h>
#include <Kros/Utils/Geometry/Pose.hpp>

#include "Kros/XrUi/Scenes/Meshes/Topologies/TopologyType.hpp"

namespace Kros::XrUi::Scenes::detail
{
	inline Ogre::Vector2 ToOgre(boost::qvm::vec<float, 2> boostQvm)
	{
		return Ogre::Vector2(X(boostQvm), Y(boostQvm));
	}

	inline Ogre::Vector3 ToOgre(boost::qvm::vec<float, 3> boostQvm)
	{
		return Ogre::Vector3(X(boostQvm), Y(boostQvm), Z(boostQvm));
	}

	inline Ogre::Vector4 ToOgre(boost::qvm::vec<float, 4> boostQvm)
	{
		return Ogre::Vector4(X(boostQvm), Y(boostQvm), Z(boostQvm), W(boostQvm));
	}

	inline Ogre::Vector2 ToOgre(boost::qvm::vec<double, 2> boostQvm)
	{
		return Ogre::Vector2(X(boostQvm), Y(boostQvm));
	}

	inline Ogre::Vector3 ToOgre(boost::qvm::vec<double, 3> boostQvm)
	{
		return Ogre::Vector3(X(boostQvm), Y(boostQvm), Z(boostQvm));
	}

	inline Ogre::Vector4 ToOgre(boost::qvm::vec<double, 4> boostQvm)
	{
		return Ogre::Vector4(X(boostQvm), Y(boostQvm), Z(boostQvm), W(boostQvm));
	}

	inline Ogre::Quaternion ToOgre(boost::qvm::quat<double> q)
	{
		return Ogre::Quaternion(Ogre::Real(S(q)), Ogre::Real(X(q)), Ogre::Real(Y(q)), Ogre::Real(Z(q)));
	}

	inline Ogre::RenderOperation::OperationType ToOgre(TopologyType topologyType)
	{
		switch (topologyType)
		{
			case TopologyType::LineList:
				return Ogre::RenderOperation::OperationType::OT_LINE_LIST;
			case TopologyType::TriangleList:
				return Ogre::RenderOperation::OperationType::OT_TRIANGLE_LIST;
		}
	}

	inline Ogre::Vector3 ToOgre(boost::qvm::vec<Utils::Geometry::Pose::Length, 3> v)
	{
		return ToOgre(boost::qvm::vec<double, 3>(v / boost::units::si::meters));
	}
}

#endif
