#include "RlPointTrackingService.hpp"

#include <opencv2/core/ocl.hpp>
#include <Kros/Aux/Media/Video/OpencvInterop.hpp>

#include "Kros/Sdk/Simulator/Viewers/SimulatorViewer.hpp"

using namespace std;
using namespace boost::qvm;
using namespace boost::units;
using namespace Kros::Utils::Geometry;
using namespace Kros::Utils::Text;
using namespace Kros::Aux::Media;
using namespace Kros::Aux::Media::Video;
using namespace Kros::XrUi::Widgets::Features;
using namespace Kros::Sdk::Simulator::Mockups;
using namespace Kros::Sdk::Simulator::Viewers;

RlPointTrackingService::RlPointTrackingService(SimulatorViewer *viewer) :
	mViewer(viewer),
	mIsEnabled(false),
	mLayer(mViewer->GetRlLayer()),
	mVideoStream(mLayer->OpenVideo()),
	mTrackingSkipFramesLeft(0)
{
}

RlPointTrackingService::~RlPointTrackingService()
{
}

bool RlPointTrackingService::GetIsEnabled()
{
	return mIsEnabled;
}

void RlPointTrackingService::SetIsEnabled(bool isEnabled)
{
	if (mIsEnabled != isEnabled)
	{
		const auto oldIsEnabled = exchange(mIsEnabled, isEnabled);

		if (!mIsEnabled)
			Reset();

		mIsEnabledChanged(oldIsEnabled, mIsEnabled);
	}
}

namespace
{
	struct Ray2d
	{
		static Ray2d Flatten(const Ray &ray, vec<double, 3> newX, vec<double, 3> newY);

		vec<quantity<si::length>, 2> Start;
		vec<double, 2> Direction;

		Ray2d(vec<quantity<si::length>, 2> start, vec<double, 2> direction);
	};

	inline Ray2d Ray2d::Flatten(const Ray &ray, vec<double, 3> newX, vec<double, 3> newY)
	{
		return
			Ray2d
			(
				{ dot(ray.GetStart(), newX), dot(ray.GetStart(), newY) },
				{ dot(ray.GetDirection(), newX), dot(ray.GetDirection(), newY) }
			);
	}

	inline Ray2d::Ray2d(vec<quantity<si::length>, 2> start, vec<double, 2> direction) :
		Start(start),
		Direction(normalized(direction))
	{
	}

	std::optional<vec<quantity<si::length>, 3>> GetRoughIntersection(const Ray &ray0, const Ray &ray1)
	{
		auto crossed = cross(ray0.GetDirection(), ray1.GetDirection());
		const auto crossedMag = mag(crossed);

		if (crossedMag == 0)
			return nullopt;
		
		crossed /= crossedMag;

		const auto flatX = normalized(cross(ray0.GetDirection(), crossed));
		const auto flatY = normalized(cross(crossed, flatX));

		const auto ray0Flat = Ray2d::Flatten(ray0, flatX, flatY);
		const auto ray1Flat = Ray2d::Flatten(ray1, flatX, flatY);

		const auto intersectionFlat =
			dot(ray1Flat.Start, ray0Flat.Direction) * ray0Flat.Direction +
			dot(ray0Flat.Start, ray1Flat.Direction) * ray1Flat.Direction;

		const auto u = dot(intersectionFlat, ray0Flat.Direction) - dot(ray0Flat.Start, ray0Flat.Direction);
		cout << "u = " << u / si::meters << "m" << endl;

		const auto intersection0 = ray0.GetPointAtLength(u);
		const auto intersection1 = ray1.GetPointAtLength(dot(intersectionFlat, ray1Flat.Direction) - dot(ray1Flat.Start, ray1Flat.Direction));

		cout << "intersection0.Z = " << Z(intersection0) / si::meters << "m" << endl;

		return (intersection0 + intersection1) / 2;
	}

	Ray GetAverageRay(const Ray &ray0, const Ray &ray1)
	{
		return
			Ray
			(
				(ray0.GetStart() + ray1.GetStart()) / 2,
				normalized(ray0.GetDirection() + ray1.GetDirection())
			);
	}
}

void RlPointTrackingService::HandleTick()
{
	if (mIsEnabled)
	{
		cv::ocl::setUseOpenCL(true);
		if (!cv::ocl::useOpenCL())
			throw runtime_error("Failed to use OpenCV w/ OpenCL.");

		//constexpr int FramesToSkip = 60*4 - 1;
		//constexpr int FramesToSkip = 15 - 1;
		constexpr int FramesToSkip = 0;

		if (mTrackingSkipFramesLeft-- > 0)
			return;
		else
			mTrackingSkipFramesLeft = FramesToSkip;

		const auto &optics = mLayer->GetCorrectedOptics();
		const auto message = mVideoStream->Read();

		if (const auto *frame = any_cast<Video::Frame>(&message))
		{
			const auto opticalSpace = mLayer->GetSpace();
			const auto stereoFormat = frame->GetFormat()->GetStereoFormat();

			for (const auto channel : optics.GetChannels())
			{
				const auto subimage = frame->GetSubimage(channel);
				array<cv::Point2d, 4> points;
				const auto resolution = stereoFormat.GetResolution(channel);

				if (subimage.GetWholeImage().GetPlaneCount() != 1)
					throw logic_error("Internal Kros Error: Real Life video formats with more than one plane are not supported yet.");

				const auto subimageOpencv = ToOpencvInputArray(subimage, 0);

				if (mQrCodeDetector.detect(subimageOpencv, points))
				{
					bool textDecoded;

					{
						utf8 text = mQrCodeDetector.decode(subimageOpencv, points);
						textDecoded = (text != "");

						if (textDecoded)
						{
							if (mRlTexts.count(channel))
								mRlTexts.at(channel) = move(text);
							else
								mRlTexts.emplace(channel, move(text));
						}
					}

					if (textDecoded)
					{
						const double avgXOpencv = (get<0>(points).x + get<1>(points).x + get<2>(points).x + get<3>(points).x)/4;
						const double avgYOpencv = (get<0>(points).y + get<1>(points).y + get<2>(points).y + get<3>(points).y)/4;

						const double avgX = (avgXOpencv / X(resolution)) - 0.5;
						const double avgY = 0.5 - (avgYOpencv / Y(resolution));

						const auto &view = optics.GetView(channel);
						const auto viewerOpticalPose = mViewer->GetSpace().GetRelationPose(opticalSpace).value();
						const auto projectionRay = view.GetProjectionRay(avgX, avgY).RelativeTo(viewerOpticalPose);

						if (mRlRays.count(channel))
							mRlRays.at(channel) = projectionRay;
						else
							mRlRays.emplace(channel, projectionRay);

						/*
						if (mRlTestRays.count(channel))
							mRlTestRays.at(channel)->SetSpecifiedIsPresented(true);
						else
							mRlTestRays.emplace(channel, AddChildUnowned(make_unique<XrUi::Tests::TestRay>()));
						
						const auto &ray = mRlTestRays.at(channel);
						ray->SetPosition(projectionRay.GetStart());
						ray->SetDirection(projectionRay.GetDirection());
						*/

						mTrackingSkipFramesLeft = 0;
					}
					else
					{
						if (mRlTexts.count(channel))
							mRlTexts.at(channel) = nullopt;

						if (mRlRays.count(channel))
							mRlRays.at(channel) = nullopt;

						if (mRlTestRays.count(channel))
							mRlTestRays.at(channel)->SetSpecifiedIsPresented(false);
					}
				}
				else
				{
					if (mRlTexts.count(channel))
						mRlTexts.at(channel) = nullopt;

					if (mRlRays.count(channel))
						mRlRays.at(channel) = nullopt;

					if (mRlTestRays.count(channel))
						mRlTestRays.at(channel)->SetSpecifiedIsPresented(false);
				}
			}

			RlPositioning positioning;

			const auto rayCenter = mRlRays[StereoChannel::Center];
			const auto rayLeft = mRlRays[StereoChannel::Left];
			const auto rayRight = mRlRays[StereoChannel::Right];

			if (rayLeft and rayRight)
			{
				/*
				const auto point = GetRoughIntersection(*rayLeft, *rayRight);

				if (point)
					positioning = *point;
				*/
				positioning = GetAverageRay(*rayLeft, *rayRight);
			}
			else if (rayCenter)
				positioning = *rayCenter;
			else if (rayRight)
				positioning = *rayRight;
			else if (rayLeft)
				positioning = *rayLeft;
			else
				positioning = nullopt;

			if (const auto n = get_if<nullopt_t>(&positioning))
			{
				if (mRlPoint)
					mRlPoint->SetPositioning(*n);

				mRlPoint = nullptr;
				mRlMarker = nullptr;
				mRlMarkerLabel = nullptr;
			}
			else
			{
				if (!mRlPoint)
					mRlPoint = make_shared<RlPoint>(mViewer->GetSpace());
				
				mRlPoint->SetPositioning(positioning);

				if (!mRlMarker)
				{
					if (const auto station = mViewer->GetStation())
					{
						mRlMarker = station->CreateRlMarker(mRlPoint);
						mRlMarker->SetTitle("QR Code");
						mRlMarker->SetTitleIsVisible(true);

						auto rlMarkerLabel = make_unique<Label>("l", "<QR Code>");
						mRlMarkerLabel = rlMarkerLabel.get();
						mRlMarker->SetInnerWidget(move(rlMarkerLabel));
					}
				}

				if (const auto centerText = mRlTexts[StereoChannel::Center])
					mRlMarkerLabel->SetValue(*centerText);
				else if (const auto rightText = mRlTexts[StereoChannel::Right])
					mRlMarkerLabel->SetValue(*rightText);
				else if (const auto leftText = mRlTexts[StereoChannel::Left])
					mRlMarkerLabel->SetValue(*leftText);
				else
					mRlMarkerLabel->SetValue("<unknown>");
			}
		}
		else
			Reset();
	}
}

void RlPointTrackingService::Reset()
{
	if (mRlPoint)
		mRlPoint->SetPositioning(nullopt);

	mRlPoint = nullptr;
	mRlMarker = nullptr;
	mRlMarkerLabel = nullptr;

	for (auto &rayPair : mRlRays)
		rayPair.second = nullopt;

	for (const auto &rayPair : mRlTestRays)
		rayPair.second->SetSpecifiedIsPresented(false);
}
