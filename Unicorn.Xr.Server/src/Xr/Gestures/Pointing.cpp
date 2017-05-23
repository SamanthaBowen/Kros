#include <utility>
#include <iostream>
#include "Pointing.hpp"

using namespace std;
using namespace boost::qvm;

using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Gestures;

Pointing::Pointing()
{
	AddUnmadeHandler
	(
		[this]()
		{
			mRayChanged.disconnect_all_slots();
		}
	);
}

shared_ptr<Gesture> Pointing::RelativeTo(shared_ptr<Entity> entity)
{
	shared_ptr<RelativePointing> g = make_shared<RelativePointing>(shared_from_this(), entity);

	if (g->Check())
		return g;
	else
		return nullptr;
}

AbsolutePointing::AbsolutePointing(Ray &&ray) :
	mRay(std::move(ray))
{
}

Ray AbsolutePointing::GetRay() const
{
	return mRay;
}

void AbsolutePointing::SetRay(const Ray &ray)
{
	auto &&oldRay = exchange(mRay, ray);

	mRayChanged(oldRay, mRay);
	mUpdated();
}

void AbsolutePointing::Unmake()
{
	mUnmade();
}

Ray RelativePointing::Transform(const Pose &pose, const Ray &ray)
{
	return pose.GetParentToSelfTransformationMatrix() * ray;
}

RelativePointing::RelativePointing(std::shared_ptr<Pointing> baseGesture, std::shared_ptr<Entity> entity) :
	RelativeGesture(baseGesture, entity)
{
	AddUnmadeHandler
		(
			[this]()
			{
				mBaseRayChangedConnection.disconnect();
			}
		);

	mBaseRayChangedConnection =
		baseGesture->AddRayChangedHandler
		(
			[this](auto &&o, auto &&n) { OnRayChanged(Transform(mEntity->GetPose(), o), Transform(mEntity->GetPose(), n)); }
		);
}

Ray RelativePointing::GetRay() const
{
	return Transform(mEntity->GetPose(), mBaseGesture->GetRay());
}

void RelativePointing::HandleEntityPoseChanged(const Pose &oldPose, const Pose &newPose)
{
	OnRayChanged(Transform(oldPose, mBaseGesture->GetRay()), Transform(newPose, mBaseGesture->GetRay()));
}

void RelativePointing::OnRayChanged(const Ray &oldRay, const Ray &newRay)
{
	mRayChanged(oldRay, newRay);

	if (Check())
		mUpdated();
	else
		mUnmade();
}

bool RelativePointing::Check()
{
	return GetRay().Intersects(mEntity->GetGestureBoundingBox()).first;
}
