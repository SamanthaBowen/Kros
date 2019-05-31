#include "SkeletonOverlay.hpp"

#include "BoneOverlay.hpp"
#include "SiteOverlay.hpp"

using namespace std;
using namespace Unicorn::Xr::Input::Skeletons;
using namespace Unicorn::Xr::Input::SkeletonOverlays;

SkeletonOverlay::SkeletonOverlay(Skeleton *skeleton) :
	mSkeleton(skeleton)
{
	Add(mSkeleton->LeftArm);
}

void SkeletonOverlay::Add(Arm &arm)
{
	Add(arm.Shoulder);
	Add(arm.UpperArm);
	Add(arm.Elbow);
	Add(arm.Forearm);
	Add(arm.Wrist);
	Add(arm.Hand);
}

void SkeletonOverlay::Add(Bone &bone)
{
	AddChild(make_unique<BoneOverlay>(&bone));
}

void SkeletonOverlay::Add(Finger &finger)
{
	Add(finger.Cmc);
	Add(finger.Metacarpal);
	Add(finger.Mcp);
	Add(finger.ProximalPhalanx);
	Add(finger.Pip);
	Add(finger.IntermediatePhalanx);
	Add(finger.Dip);
	Add(finger.DistalPhalanx);
	Add(finger.Tip);
}

void SkeletonOverlay::Add(Hand &hand)
{
	Add(hand.Carpus);
	Add(hand.Palm);
	Add(hand.Back);
	Add(hand.Thumb);
	Add(hand.FirstFinger);
	Add(hand.SecondFinger);
	Add(hand.ThirdFinger);
	Add(hand.ForthFinger);
}

void SkeletonOverlay::Add(Site &site)
{
	AddChild(make_unique<SiteOverlay>(&site));
}

void SkeletonOverlay::Add(Thumb &thumb)
{
	Add(thumb.Cmc);
	Add(thumb.Metacarpal);
	Add(thumb.Mcp);
	Add(thumb.ProximalPhalanx);
	Add(thumb.Ip);
	Add(thumb.DistalPhalanx);
	Add(thumb.Tip);
}
