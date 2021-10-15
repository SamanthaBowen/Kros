#ifndef Kros_XrUi_Scenes_Renderers_detail_OgreClassicInterop_hpp
#define Kros_XrUi_Scenes_Renderers_detail_OgreClassicInterop_hpp

#include <boost/qvm/vec_access.hpp>
#include <Ogre.h>

namespace Kros::XrUi::Scenes::detail
{
	inline Ogre::Vector3 ToOgre(boost::qvm::vec<double, 3> boostQvm)
	{
		return Ogre::Vector3(X(boostQvm), Y(boostQvm), Z(boostQvm));
	}
}

#endif
