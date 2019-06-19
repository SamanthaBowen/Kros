#include "Space.hpp"

#ifndef Unicorn_Xr_Geometry_SpaceOrigin_hpp
#define Unicorn_Xr_Geometry_SpaceOrigin_hpp

#include <memory>
#include <boost/signals2/signal.hpp>
#include "Unicorn/Xr/Pose.hpp"

namespace Unicorn::Xr::Geometry
{
	namespace detail
	{
		class SpaceRelationVariable;
	}

	class SpaceOrigin :
		public std::enable_shared_from_this<SpaceOrigin>
	{
		friend detail::SpaceRelationVariable;

		public:
			Space GetCurrentSpace() const;
			void SetCurrentSpace(Space currentSpace);
			bool GetIsRoot() const;

			Space GetPermanentSpace() const;

			//template <typename Handler>
			//boost::signals2::connection AddCurrentSpaceChangedHandler(Handler &&handler);
		private:
			Space mCurrentSpace;
			boost::signals2::signal<void (const Space &oldSpace, const Space &newSpace)> mCurrentSpaceChanged;

			// NOTE: This is mutable so that event handlers can be added even via const reference.
			mutable boost::signals2::signal<void ()> mOriginsChanged;

			boost::signals2::scoped_connection mCurrentSpaceOriginsChangedConnection;

			// TODO: Relations
	};

	inline Space SpaceOrigin::GetCurrentSpace() const
	{
		return mCurrentSpace;
	}

	inline bool SpaceOrigin::GetIsRoot() const
	{
		return (mCurrentSpace.mOrigin == nullptr);
	}

	inline Space SpaceOrigin::GetPermanentSpace() const
	{
		return Space(shared_from_this(), SpaceRelation::GetIdentity());
	}

	/*
	template <typename Handler>
	inline boost::signals2::connection SpaceOrigin::AddCurrentSpaceChangedHandler(Handler &&handler)
	{
		return mCurrentSpaceChanged.connect(std::forward<Handler>(handler));
	}
	*/
}

#endif
