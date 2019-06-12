#ifndef Unicorn_Xr_detail_BoostQvmToOgre_hpp
#define Unicorn_Xr_detail_BoostQvmToOgre_hpp

#include <boost/qvm/mat.hpp>
#include <boost/qvm/mat_access.hpp>
#include <boost/qvm/map_mat_vec.hpp>
#include <boost/qvm/quat.hpp>
#include <boost/qvm/quat_operations.hpp>

#include <OgreMatrix4.h>

namespace Unicorn::Xr::detail
{
	inline Ogre::Vector4 ToOgre(const boost::qvm::vec<double, 4> &bq)
	{
		return Ogre::Vector4(X(bq), Y(bq), Z(bq), W(bq));
	}

	inline Ogre::Matrix4 ToOgre(const boost::qvm::mat<double, 4, 4> &bq)
	{
		return
			Ogre::Matrix4
			(
				boost::qvm::A<0, 0>(bq), boost::qvm::A<0, 1>(bq), boost::qvm::A<0, 2>(bq), boost::qvm::A<0, 3>(bq),
				boost::qvm::A<1, 0>(bq), boost::qvm::A<1, 1>(bq), boost::qvm::A<1, 2>(bq), boost::qvm::A<1, 3>(bq),
				boost::qvm::A<2, 0>(bq), boost::qvm::A<2, 1>(bq), boost::qvm::A<2, 2>(bq), boost::qvm::A<2, 3>(bq),
				boost::qvm::A<3, 0>(bq), boost::qvm::A<3, 1>(bq), boost::qvm::A<3, 2>(bq), boost::qvm::A<3, 3>(bq)
			);
	}

	inline boost::qvm::vec<double, 4> ToBoostQvm(const Ogre::Vector4 &ogre)
	{
		return
			{ ogre.x, ogre.y, ogre.z, ogre.w };
	}

	inline boost::qvm::mat<double, 4, 4> ToBoostQvm(const Ogre::Matrix4 &ogre)
	{
		boost::qvm::mat<double, 4, 4> bq;

		boost::qvm::row<0>(bq) = boost::qvm::vec<double, 4> { ogre[0][0], ogre[0][1], ogre[0][2], ogre[0][3] };
		boost::qvm::row<1>(bq) = boost::qvm::vec<double, 4> { ogre[1][0], ogre[1][1], ogre[1][2], ogre[1][3] };
		boost::qvm::row<2>(bq) = boost::qvm::vec<double, 4> { ogre[2][0], ogre[2][1], ogre[2][2], ogre[2][3] };
		boost::qvm::row<3>(bq) = boost::qvm::vec<double, 4> { ogre[3][0], ogre[3][1], ogre[3][2], ogre[3][3] };

		return bq;
	}

	inline boost::qvm::quat<double> ToBoostQvmNormalized(const Ogre::Quaternion &ogre)
	{
		boost::qvm::quat<double> boostQvm { ogre.w, ogre.x, ogre.y, ogre.z };

		return normalized(boostQvm);
	}
}

#endif
