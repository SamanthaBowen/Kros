#ifndef Unicorn_Xr_Input_Skeletons_Joint_hpp
#define Unicorn_Xr_Input_Skeletons_Joint_hpp

#include <memory>
#include <boost/qvm/quat.hpp>
#include <boost/signals2/connection.hpp>
#include <Unicorn/Aux/Input/State.hpp>
#include <Unicorn/Aux/Input/StorageState.hpp>

#include "Site.hpp"
#include "Bone.hpp"

namespace Unicorn::Xr::Input::Skeletons
{
	class Skeleton;

	class Joint final :
		public Site
	{
		friend Skeleton;

		public:
			Joint();
			virtual ~Joint() override = default;

			std::shared_ptr<Aux::Input::State<const boost::qvm::quat<double>>> GetBendState() const;
			void SetBendState(std::shared_ptr<Aux::Input::State<const boost::qvm::quat<double>>> bendState);
		private:
			Bone *mBone;

			std::shared_ptr<Aux::Input::StorageState<boost::qvm::quat<double>>> mAutoBendState;
			std::shared_ptr<Aux::Input::State<const boost::qvm::quat<double>>> mBendState;

			boost::signals2::scoped_connection mBoneSpaceRelationChangedConnection;

			void SetBone(Bone *bone);

			void HandleBoneSpaceRelationChanged
			(
				const Geometry::SpaceRelation &oldRelation,
				const Geometry::SpaceRelation &newRelation
			);
	};
}

#endif
