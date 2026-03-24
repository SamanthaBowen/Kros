/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#include "SimulatorViewer.hpp"

#include <Kros/Aux/Geolocation/Measurers/FixedMeasurer.hpp>

#include <Kros/XrUi/detail/Sdl3/Sdl3KeyboardProvider.hpp>
#include <Kros/XrUi/Geolocation/EarthView.hpp>
#include <Kros/XrUi/Geolocation/TrackedEntityMeasurer.hpp>
#include <Kros/XrUi/Input/BasicTextInputMethod.hpp>
#include <Kros/XrUi/Input/OisKeyboard.hpp>
#include <Kros/XrUi/Input/TestKeyboardBehavior.hpp>
#include <Kros/XrUi/Input/Actions/Text.hpp>

#include "Kros/Sdk/Simulator/Mockups/Orbiting/Orbit.hpp"

using namespace std;
using namespace std::chrono_literals;
using namespace boost::qvm;
using namespace boost::units;
using namespace Kros::Utils::Geometry;
using namespace Kros::Utils::Text;

using namespace Kros::Aux::Geolocation;
using namespace Kros::Aux::Media;
using namespace Kros::Aux::Media::Video;
using namespace Kros::Aux::Input;

using namespace Kros::XrUi;
using namespace Kros::XrUi::detail;
using namespace Kros::XrUi::Geolocation;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Input;
using namespace Kros::XrUi::Input::Skeletons;
using namespace Kros::XrUi::Layers;
using namespace Kros::XrUi::Widgets;
using namespace Kros::XrUi::Widgets::Containers;
using namespace Kros::XrUi::Widgets::Features;

using namespace Kros::Sdk::Simulator::Controllers;
using namespace Kros::Sdk::Simulator::Mockups;
using namespace Kros::Sdk::Simulator::Mockups::MediaControl;
using namespace Kros::Sdk::Simulator::Mockups::Orbiting;
using namespace Kros::Sdk::Simulator::Viewers;

SimulatorViewer::PrimaryCaretInfo::PrimaryCaretInfo(TextCaret *caret, boost::signals2::scoped_connection rootChangedConnection, boost::signals2::scoped_connection removedConnection) :
	Caret(caret),
	RootChangedConnection(move(rootChangedConnection)),
	RemovedConnection(move(removedConnection))
{
}

SimulatorViewer::SimulatorViewer
(
	Earth *earth, optional<RlCameraSet> &&rlCameraSet,
	function<unique_ptr<SkeletonController> (SimulatorViewer*)> skeletonControllerFactory
) :
	SimulatorViewer("Simulator Viewer", earth, move(rlCameraSet), move(skeletonControllerFactory))
{
}

SimulatorViewer::SimulatorViewer
(
	const Utils::Text::utf8 &name,
	Earth *earth, optional<RlCameraSet> &&rlCameraSet,
	function<unique_ptr<SkeletonController> (SimulatorViewer*)> skeletonControllerFactory
) :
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
	mRlLayer(rlCameraSet ? make_shared<RlLayer>(GetSpace(), move(*rlCameraSet).GetSource(), move(*rlCameraSet).GetOptics()) : nullptr)
{
	// Nintendo NY (10 Rockefeller Plaza, New York, NY 10020)
	const auto geoNyNintendo = Wgs(40.758077*degree::degrees, -73.979443*degree::degrees);

	const auto fixedOrigin = make_shared<FixedMeasurer>(Status(geoNyNintendo));
	mGeolocationMeasurer = make_shared<TrackedEntityMeasurer>(fixedOrigin, this);

	AddChild(make_shared<EarthView>(earth, mGeolocationMeasurer));

	mKeyboard = Sdl3KeyboardProvider::GetInstance()->Sdl3KeyboardProvider::GetControllers().at(0);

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
		mRlPointTracking = make_shared<RlPointTrackingService>(this);
	}

	mVrLayerSlot = make_shared<WrapperLayer>();
	AddLayer(mVrLayerSlot);
	mVrActivityWindowStubContainer->SetSpecifiedIsPresented(false);

	if (skeletonControllerFactory)
		mSkeletonController = skeletonControllerFactory(this);
}

SimulatorViewer::~SimulatorViewer()
{
}

Space SimulatorViewer::GetStageSpace() const
{
	if (const auto orbit = GetStationOrbit())
		return orbit->GetAdjustedRootSpace();
	else
		return GetRoot()->GetSpace();
}

shared_ptr<RlLayer> SimulatorViewer::GetRlLayer() const
{
	return mRlLayer;
}

shared_ptr<RlPointTrackingService> SimulatorViewer::GetRlPointTrackingService()
{
	return mRlPointTracking;
}

const Skeleton *SimulatorViewer::GetSkeleton() const
{
	return nullptr;
}

SimulatorViewer::Frequency SimulatorViewer::GetRlVideoFramerate()
{
	if (mRlLayer)
		return mRlLayer->GetVideoFramerate();
	else
		return Frequency::from_value(0.0);
}

SimulatorViewer::Frequency SimulatorViewer::GetRlRenderFramerate()
{
	if (mRlLayer)
		return mRlLayer->GetRenderFramerate();
	else
		return Frequency::from_value(0.0);
}

SimulatorViewer::Duration SimulatorViewer::GetRlVideoLatency()
{
	if (mRlLayer)
		return mRlLayer->GetVideoLatency();
	else
		return Duration::from_value(numeric_limits<double>::infinity());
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
		mVrActivityWindowStubContainer->AddWidgetUnowned(mVrActivityWindowStub);

		mVrLayerSlot->SetInnerLayer(vrActivity->GetLayer());
	}
	else
	{
		mVrActivityWindowStub = nullptr;
		mVrLayerSlot->SetInnerLayer(nullptr);

		mVrActivityWindowStubContainer->SetSpecifiedIsPresented(false);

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

Station *SimulatorViewer::GetStation()
{
	return nullptr;
}

Orbit* SimulatorViewer::GetStationOrbit()
{
	return ((const SimulatorViewer *)(this))->GetStationOrbit();
}

Orbit* SimulatorViewer::GetStationOrbit() const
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
			// TODO: Why is it not already the responsibility of TextFields to remove carets when it its root changes?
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

shared_ptr<Player> SimulatorViewer::GetPlayer()
{
	return mPlayer;
}

void SimulatorViewer::SetPlayer(shared_ptr<Player> player)
{
	const auto oldPlayer = exchange(mPlayer, move(player));

	mPlayerChanged(oldPlayer, mPlayer);
}
