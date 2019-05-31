#ifndef Unicorn_Xr_Input_Skeletons_Joint_hpp
#define Unicorn_Xr_Input_Skeletons_Joint_hpp

#include <memory>
#include <boost/qvm/quat.hpp>
#include <Unicorn/Aux/Input/StorageState.hpp>
#include "Site.hpp"
#include "Bone.hpp"

namespace Unicorn::Xr::Input::Skeletons
{
	class Skeleton;

	class Joint :
		public Site
	{
		friend Skeleton;

		public:
			std::shared_ptr<Aux::Input::State<const boost::qvm::quat<double>>> GetBendState() const;
			void SetBend(const boost::qvm::quat<double> &bend);
		private:
			Bone *mBone;
			std::shared_ptr<Aux::Input::StorageState<boost::qvm::quat<double>>> mBendState;
	};
}

#endif
