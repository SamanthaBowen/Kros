#include "SimulatorViewer.hpp"

#include <Unicorn/Aux/Geolocation/Measurers/FixedMeasurer.hpp>
#include <Unicorn/Aux/Media/Video/OpencvInterop.hpp>

#include <Unicorn/Xr/Geolocation/EarthView.hpp>
#include <Unicorn/Xr/Geolocation/TrackedEntityMeasurer.hpp>
#include <Unicorn/Xr/Input/BasicTextInputMethod.hpp>
#include <Unicorn/Xr/Input/OisKeyboard.hpp>
#include <Unicorn/Xr/Input/TestKeyboardBehavior.hpp>
#include <Unicorn/Xr/Input/Actions/Text.hpp>

#include "Unicorn/Sdk/Simulator/Mockups/Orbiting/Orbit.hpp"

using namespace std;
using namespace std::chrono_literals;
using namespace boost::qvm;
using namespace boost::units;
using namespace Unicorn::Utils::Geometry;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Aux::Geolocation;
using namespace Unicorn::Aux::Media;
using namespace Unicorn::Aux::Media::Video;
using namespace Unicorn::Aux::Input;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Geolocation;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Input;
using namespace Unicorn::Xr::Input::Skeletons;
using namespace Unicorn::Xr::Layers;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Xr::Widgets::Features;

using namespace Unicorn::Sdk::Simulator::Controllers;
using namespace Unicorn::Sdk::Simulator::Mockups;
using namespace Unicorn::Sdk::Simulator::Mockups::Orbiting;
using namespace Unicorn::Sdk::Simulator::Viewers;

struct SimulatorViewer::PrimaryCaretInfo
{
	TextCaret *Caret;
	boost::signals2::scoped_connection RootChangedConnection;
	boost::signals2::scoped_connection RemovedConnection;

	inline PrimaryCaretInfo(TextCaret *caret, boost::signals2::scoped_connection rootChangedConnection, boost::signals2::scoped_connection removedConnection) :
		Caret(caret),
		RootChangedConnection(move(rootChangedConnection)),
		RemovedConnection(move(removedConnection))
	{
	}
};

SimulatorViewer::SimulatorViewer(Earth *earth, optional<RlCameraSet> &&rlCameraSet) :
	SimulatorViewer("Simulator Viewer", earth, move(rlCameraSet))
{
}

SimulatorViewer::SimulatorViewer(const Utils::Text::utf8 &name, Earth *earth, optional<RlCameraSet> &&rlCameraSet) :
	Viewer(name),
	mTextInputMethod
	(
		make_shared<MultiInputMethod>
		(
			Actions::Text::PrimaryCaretCreated,
			Actions::Text::Caret::Remove,
			Actions::Text::Caret::Move,
			Actions::Text::Caret::Insert,
			Actions::Text::Caret::Erase,
			Actions::Text::Caret::StartSelection,
			Actions::Text::Caret::StopSelection
		)
	),
	mVrActivityWindowStubContainer(AddChildUnowned(make_unique<FilledContainer>())),
	mRlLayer(rlCameraSet ? make_shared<RlLayer>(GetSpace(), move(*rlCameraSet).GetSource(), move(*rlCameraSet).GetOptics()) : nullptr),
	mRlTrackingSkipFramesLeft(0)
{
	// Nintendo NY (10 Rockefeller Plaza, New York, NY 10020)
	const auto geoNyNintendo = Wgs(40.758077*degree::degrees, -73.979443*degree::degrees);

	const auto fixedOrigin = make_shared<FixedMeasurer>(Status(geoNyNintendo));
	mGeolocationMeasurer = make_shared<TrackedEntityMeasurer>(fixedOrigin, this);

	AddChild(make_shared<EarthView>(earth, mGeolocationMeasurer));

	mKeyboard = make_shared<OisKeyboard>();

	{
		auto physicalKeyboardInputMethod =
			make_shared<BasicTextInputMethod>
			(
				mKeyboard,
				make_shared<TestKeyboardBehavior>()
			);

		physicalKeyboardInputMethod->SetLevelsSticky(false);
		physicalKeyboardInputMethod->SetKeyHoldDelay(500ms);

		AddTextInputMethod(move(physicalKeyboardInputMethod));
	}

	mPrimaryCaretCreated = mTextInputMethod->Access(Actions::Text::PrimaryCaretCreated).get();

	mTextInputMethod->Access(Actions::Text::Caret::Remove)->AddSignaledHandler
	(
		[](const auto &caret)
		{
			// TODO: caret->RemoveSelf(); ?
		}
	);

	mTextInputMethod->Access(Actions::Text::Caret::Move)->AddSignaledHandler
	(
		[this](const auto &caretMove)
		{
			auto *caret = const_cast<TextCaret*>(caretMove.Caret.get());

			if (mPrimaryCaretInfos.count(caret))
				caret->MoveTo(caretMove.Value);
		}
	);

	mTextInputMethod->Access(Actions::Text::Caret::Insert)->AddSignaledHandler
	(
		[this](const auto &caretInsert)
		{
			auto *caret = const_cast<TextCaret*>(caretInsert.Caret.get());

			if (mPrimaryCaretInfos.count(caret))
				caret->Insert(caretInsert.Value);
		}
	);

	mTextInputMethod->Access(Actions::Text::Caret::Erase)->AddSignaledHandler
	(
		[this](const auto &caretErase)
		{
			auto *caret = const_cast<TextCaret*>(caretErase.Caret.get());

			if (mPrimaryCaretInfos.count(caret))
				caret->Erase(caretErase.Value);
		}
	);

	mTextInputMethod->Access(Actions::Text::Caret::StartSelection)->AddSignaledHandler
	(
		[this](const auto &caretStartSelection)
		{
			auto *caret = const_cast<TextCaret*>(caretStartSelection.Caret.get());

			if (mPrimaryCaretInfos.count(caret))
				caret->StartAttachedSelection();
		}
	);

	mTextInputMethod->Access(Actions::Text::Caret::StopSelection)->AddSignaledHandler
	(
		[this](const auto &caretStopSelection)
		{
			auto *caret = const_cast<TextCaret*>(caretStopSelection.Caret.get());

			if (mPrimaryCaretInfos.count(caret))
				caret->StopAttachedSelection();
		}
	);

	if (mRlLayer)
	{
		AddLayer(mRlLayer);
		mRlVideoStream = mRlLayer->OpenVideo();
	}

	mVrLayerSlot = make_shared<WrapperLayer>();
	AddLayer(mVrLayerSlot);
	mVrActivityWindowStubContainer->SetSpecifiedIsPresented(false);
}

SimulatorViewer::~SimulatorViewer()
{
}

Space SimulatorViewer::GetStageSpace() const
{
	return GetRoot()->GetSpace();
}

shared_ptr<RlLayer> SimulatorViewer::GetRlLayer() const
{
	return mRlLayer;
}

const Skeleton *SimulatorViewer::GetSkeleton() const
{
	return nullptr;
}

bool SimulatorViewer::GetHasFullspaceVrActivity() const
{
	return mVrLayerSlot->GetInnerLayer() != nullptr;
}

void SimulatorViewer::SetVrFullspaceActivity(Mockups::VrActivity *vrActivity)
{
	if (vrActivity)
	{
		constexpr auto zeroLength = Length::from_value(0);

		if (const auto orbit = GetStationOrbit())
			orbit->SetSpecifiedIsPresented(false);
		if (const auto station = GetStation())
			station->SetSpecifiedIsPresented(false);

		mVrActivityWindowStubContainer->SetPose(zeroLength, zeroLength, -GetStationOrbit()->GetRadius());
		mVrActivityWindowStub = make_unique<VrActivityWindowStubWindow>(vrActivity->GetWindow());

		// TODO: use AddWidgetUnowned(mVrActivityWindowStub) instead
		mVrActivityWindowStubContainer->AddWidget(mVrActivityWindowStub.get());

		mVrLayerSlot->SetInnerLayer(vrActivity->GetLayer());
	}
	else
	{
		mVrActivityWindowStub = nullptr;
		mVrLayerSlot->SetInnerLayer(nullptr);

		SetIsVrActivityWindowStubPresented(false);

		if (const auto orbit = GetStationOrbit())
			orbit->SetSpecifiedIsPresented(true);
		if (const auto station = GetStation())
			station->SetSpecifiedIsPresented(true);
	}
}

bool SimulatorViewer::GetIsVrActivityWindowStubPresented() const
{
	return mVrActivityWindowStubContainer->GetSpecifiedIsPresented();
}

void SimulatorViewer::SetIsVrActivityWindowStubPresented(bool isPresented)
{
	if (GetHasFullspaceVrActivity())
		mVrActivityWindowStubContainer->SetSpecifiedIsPresented(isPresented);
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

void SimulatorViewer::UpdateRlTracking()
{
	//constexpr int FramesToSkip = 60*4 - 1;
	//constexpr int FramesToSkip = 15 - 1;
	constexpr int FramesToSkip = 0;

	if (mRlTrackingSkipFramesLeft-- > 0)
		return;
	else
		mRlTrackingSkipFramesLeft = FramesToSkip;

	if (mRlLayer)
	{
		const auto &optics = mRlLayer->GetCorrectedOptics();
		const auto message = mRlVideoStream->Read();

		if (const auto *frame = any_cast<Video::Frame>(&message))
		{
			const auto opticalSpace = mRlLayer->GetSpace();
			const auto stereoFormat = frame->GetFormat()->GetStereoFormat();

			for (const auto channel : optics.GetChannels())
			{
				const auto subimage = frame->GetSubimage(channel);
				array<cv::Point2d, 4> points;
				const auto resolution = stereoFormat.GetResolution(channel);

				if (subimage.GetWholeImage().GetPlaneCount() != 1)
					throw logic_error("Internal Unicorn Error: Real Life video formats with more than one plane are not supported yet.");

				const auto subimageOpencv = ToOpencvInputArray(subimage, 0);

				if (mRlQrCodeDetector.detect(subimageOpencv, points))
				{
					bool textDecoded;

					{
						utf8 text = mRlQrCodeDetector.decode(subimageOpencv, points);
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
						const auto viewerOpticalPose = GetSpace().GetRelationPose(opticalSpace).value();
						const auto projectionRay = view.GetProjectionRay(avgX, avgY).RelativeTo(viewerOpticalPose);

						if (mRlRays.count(channel))
							mRlRays.at(channel) = projectionRay;
						else
							mRlRays.emplace(channel, projectionRay);

						/*
						if (mRlTestRays.count(channel))
							mRlTestRays.at(channel)->SetSpecifiedIsPresented(true);
						else
							mRlTestRays.emplace(channel, AddChildUnowned(make_unique<Xr::Tests::TestRay>()));
						
						const auto &ray = mRlTestRays.at(channel);
						ray->SetPosition(projectionRay.GetStart());
						ray->SetDirection(projectionRay.GetDirection());
						*/

						mRlTrackingSkipFramesLeft = 0;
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
					mRlPoint = make_shared<RlPoint>(GetSpace());
				
				mRlPoint->SetPositioning(positioning);

				if (!mRlMarker)
				{
					if (const auto station = GetStation())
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
	}
}

Station *SimulatorViewer::GetStation()
{
	return nullptr;
}

Orbit *SimulatorViewer::GetStationOrbit()
{
	return nullptr;
}

shared_ptr<TextCaret> SimulatorViewer::ConsiderCaret
(
	TextFeatureBase *target,
	const vec<Length, 3> &relativePosition
)
{
	auto caret = make_shared<TextCaret>(this, target, relativePosition);
	const auto caretRaw = caret.get();

	mPrimaryCaretInfos.emplace
	(
		piecewise_construct,
		make_tuple(caretRaw),
		make_tuple
		(
			caretRaw,
			caretRaw->AddRootChangedHandler
			(
				[this, caretRaw] (auto oldRoot, auto newRoot)
				{
					if (newRoot != GetRoot())
						caretRaw->RemoveSelf();
				}
			),
			caretRaw->AddRemovedHandler(bind(&SimulatorViewer::RemovePrimaryCaret, this, caretRaw))
		)
	);

	if (mPrimaryCaretCreated)
		mPrimaryCaretCreated->Signal(caret);

	if (const auto station = GetStation())
		station->SetKeyboardIsEnabled(true);

	return caret;
}

void SimulatorViewer::RemovePrimaryCaret(TextCaret *caret)
{
	mPrimaryCaretInfos.erase(caret);

	if (mPrimaryCaretInfos.empty())
	{
		if (const auto station = GetStation())
			station->SetKeyboardIsEnabled(false);
	}
}

shared_ptr<Measurer> SimulatorViewer::GetGeolocationMeasurer()
{
	return mGeolocationMeasurer;
}

void SimulatorViewer::AddTextInputMethod(shared_ptr<InputMethod> inputMethod)
{
	mTextInputMethod->AddInputMethod(move(inputMethod));
}

unique_ptr<RemoteSkeletonController> SimulatorViewer::CreateSkeletonController(const RemoteSkeletonAuthority &remoteSkeletonAuthority)
{
	//return make_unique<LeapMotionV2>();
	return make_unique<RemoteSkeletonController>(remoteSkeletonAuthority);
}
