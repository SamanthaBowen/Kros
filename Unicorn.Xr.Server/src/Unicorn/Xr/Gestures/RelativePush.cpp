#include "RelativePush.hpp"

using namespace std;
using namespace boost::qvm;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Gestures;

RelativePush::RelativePush(const shared_ptr<Push> &absolute, Entity *origin) :
	mAbsolute(absolute),
	mOrigin(origin->shared_from_this())
{
	mAbsoluteBoxChangedConnection =
		mAbsolute->AddBoxChangedHandler
		(
			[this](auto &&o, auto &&n)
			{
				auto keepAlive = shared_from_this();

				const Pose &originAbsPose = mOrigin->GetAbsolutePose();

				mBoxChanged(o.RelativeTo(originAbsPose), n.RelativeTo(originAbsPose));
				mUpdated();
			}
		);

	mOriginAbsolutePoseChangedConnection =
		mOrigin->AddAbsolutePoseChangedHandler
		(
			[this](auto &&oldOrigin, auto &&newOrigin)
			{
				auto keepAlive = shared_from_this();
				const Box &abs = mAbsolute->GetBox();

				mBoxChanged(abs.RelativeTo(oldOrigin), abs.RelativeTo(newOrigin));
				mUpdated();
			}
		);
}

Box RelativePush::GetBox() const
{
	return mAbsolute->GetBox().RelativeTo(mOrigin->GetAbsolutePose());
}

vec<double, 3> RelativePush::GetDirection() const
{
	return mOrigin->GetAbsoluteOrientation() * mAbsolute->GetDirection();
}

shared_ptr<Push> RelativePush::GetAbsolute() const
{
	return mAbsolute;
}
