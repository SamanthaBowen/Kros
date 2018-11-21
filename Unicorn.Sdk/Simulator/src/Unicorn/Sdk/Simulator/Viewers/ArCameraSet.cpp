#include "ArCameraSet.hpp"

#include <Unicorn/Xr/Reference/Metric.hpp>

using namespace std;
using namespace Unicorn::Xr::Reference;

using namespace Unicorn::Sdk::Simulator::Viewers;

ArCameraSet::ArCameraSet(unique_ptr<ArCamera> mono, unique_ptr<ArCamera> left, unique_ptr<ArCamera> right) :
	mMono(mono ? AddChildUnowned(move(mono)) : nullptr),
	mLeft(left ? AddChildUnowned(move(left)) : nullptr),
	mRight(right ? AddChildUnowned(move(right)) : nullptr)
{
	if (mLeft)
		mLeft->SetPosition(4*cm, 0*m, 0*m);
	if (mRight)
		mRight->SetPosition(-4*cm, 0*m, 0*m);
}

void ArCameraSet::Update()
{
	if (mMono)
		mMono->Update();
	if (mLeft)
		mLeft->Update();
	if (mRight)
		mRight->Update();
}

namespace
{
	bool PrepareCameraForRendering(const unique_ptr<ArCamera> &camera, bool overlayVisible)
	{
		if (camera)
		{
			camera->PrepareForRendering(overlayVisible);
			return true;
		}
		else
			return false;
	}
}

void ArCameraSet::PrepareForRendering(StereoChannel channel)
{
	switch (channel)
	{
		case StereoChannel::Mono:
		{
			if (PrepareCameraForRendering(mMono, true))
				PrepareCameraForRendering(mRight, false);
			else
				PrepareCameraForRendering(mRight, true);

			PrepareCameraForRendering(mLeft, false);
		}
			break;
		case StereoChannel::Left:
		{
			if (PrepareCameraForRendering(mLeft, true))
				PrepareCameraForRendering(mMono, false);
			else
				PrepareCameraForRendering(mMono, true);

			PrepareCameraForRendering(mRight, false);
		}
			break;
		case StereoChannel::Right:
		{
			if (PrepareCameraForRendering(mRight, true))
				PrepareCameraForRendering(mMono, false);
			else
				PrepareCameraForRendering(mRight, true);

			PrepareCameraForRendering(mLeft, false);
		}
			break;
	}
}
