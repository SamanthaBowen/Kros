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

#define BOOST_BIND_NO_PLACEHOLDERS

#include "Playground.hpp"

#include <cmath>
#include <string>

#include <Kros/Utils/Math/Constants.hpp>
#include <Kros/Utils/Text/utf.hpp>
#include <Kros/Aux/Geolocation/Measurer.hpp>
#include <Kros/Aux/Geolocation/Wgs.hpp>

#include <Kros/XrUi/SpatialAnchor.hpp>
#include <Kros/XrUi/TextCaret.hpp>
#include <Kros/XrUi/Geolocation/Earth.hpp>
#include <Kros/XrUi/Graphics/detail/FreeImagePicture.hpp>
#include <Kros/XrUi/Graphics/detail/OpencvPicture.hpp>

#include <Kros/XrUi/Reference/Colors.hpp>
#include <Kros/XrUi/Reference/HumanScale.hpp>
#include <Kros/XrUi/Reference/HumanDummy.hpp>
#include <Kros/XrUi/Reference/MeasurementUnits.hpp>

#include <Kros/XrUi/Sources/AdapterSource.hpp>
#include <Kros/XrUi/Sources/PropertySource.hpp>
#include <Kros/XrUi/Sources/FramePolledPropertySource.hpp>
#include <Kros/XrUi/Sources/UntieSource.hpp>

#include <Kros/XrUi/Widgets/ButtonBase.hpp>
#include <Kros/XrUi/Widgets/Expandable.hpp>
#include <Kros/XrUi/Widgets/Section.hpp>
#include <Kros/XrUi/Widgets/TestWidget.hpp>

#include <Kros/XrUi/Widgets/Containers/FreeformContainer.hpp>
#include <Kros/XrUi/Widgets/Containers/LinearContainer.hpp>
#include <Kros/XrUi/Widgets/Containers/FlowContainer.hpp>
#include <Kros/XrUi/Widgets/Containers/Grid3dContainer.hpp>
#include <Kros/XrUi/Widgets/Containers/BookContainer.hpp>
#include <Kros/XrUi/Widgets/Containers/ScrollableContainer.hpp>

#include <Kros/XrUi/Widgets/Features/Label.hpp>
#include <Kros/XrUi/Widgets/Features/PictureView.hpp>
#include <Kros/XrUi/Widgets/Features/ProcedureButton.hpp>
#include <Kros/XrUi/Widgets/Features/RangeSlider.hpp>
#include <Kros/XrUi/Widgets/Features/ScalarSlider.hpp>
#include <Kros/XrUi/Widgets/Features/Table.hpp>
#include <Kros/XrUi/Widgets/Features/TextField.hpp>
#include <Kros/XrUi/Widgets/Features/TextLineField.hpp>
#include <Kros/XrUi/Widgets/Features/ToggleButton.hpp>

#include <Kros/XrUi/Tests/TestEntity.hpp>

#include "Kros/Sdk/Simulator/Viewers/DesktopViewer.hpp"
#include "Kros/Sdk/Simulator/Viewers/OpenvrViewer.hpp"

#include "Kros/Sdk/Simulator/Mockups/BookPanel.hpp"
#include "Kros/Sdk/Simulator/Mockups/EmailPanel.hpp"
#include "Kros/Sdk/Simulator/Mockups/MinimalWindow.hpp"

#include "Kros/Sdk/Simulator/Mockups/MediaPlayer/PlaylistTable.hpp"
#include "Kros/Sdk/Simulator/Mockups/MediaPlayer/PlayerPanel.hpp"

#include "Kros/Sdk/Simulator/Mockups/Navigator/Compass.hpp"
#include "Kros/Sdk/Simulator/Mockups/Navigator/Minimap.hpp"
#include "Kros/Sdk/Simulator/Mockups/Navigator/PathSegment.hpp"
#include "Kros/Sdk/Simulator/Mockups/Navigator/TurnArrow.hpp"

#include "FpsSign.hpp"
#include "GeolocationSign.hpp"
#include "PoseSign.hpp"
#include "WelcomeSign.hpp"

#include "Kros/Sdk/Simulator/Mockups/VoxelCanvas/Canvas.hpp"

using namespace std;
using namespace std::placeholders;

using namespace boost::qvm;
using namespace boost::units;

using namespace Kros::Utils;
using namespace Kros::Utils::Math;
using namespace Kros::Utils::ObservableContainers;
using namespace Kros::Utils::Text;

using namespace Kros::Aux::Geolocation;
using namespace Kros::Aux::Graphics::Colors;

using namespace Kros::XrUi;
using namespace Kros::XrUi::Geolocation;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Gestures;
using namespace Kros::XrUi::Graphics;
using namespace Kros::XrUi::Graphics::detail;
using namespace Kros::XrUi::Reference;
using namespace Kros::XrUi::Sources;
using namespace Kros::XrUi::Styling;
using namespace Kros::XrUi::Widgets;
using namespace Kros::XrUi::Widgets::Containers;
using namespace Kros::XrUi::Widgets::Features;
using namespace Kros::XrUi::Tests;

using namespace Kros::Sdk::Simulator;
using namespace Kros::Sdk::Simulator::Mockups;
using namespace Kros::Sdk::Simulator::Playgrounds;
using namespace Kros::Sdk::Simulator::Viewers;

namespace
{
	double GetHeadingAngle(const vec<Length, 3> &delta)
	{
		return
			atan2
			(
				-double(X(delta) / si::meters),
				-double(Z(delta) / si::meters)
			);
	}

	void AddStraightPathLandmarkSegment(Earth *earth, Location start, Location end)
	{
		const auto startStatus = Status(start);

		auto delta = Pose(Status(end)).RelativeTo(Pose(startStatus));
		const auto deltaMag = mag(delta.Position);

		if (deltaMag > 2*m)
		{
			const auto latAvg = (end.GetLatitude() + start.GetLatitude()) / 2;
			const auto lonAvg = (end.GetLongitude() + start.GetLongitude()) / 2;
			const auto altAvg = (end.GetAltitude() + start.GetAltitude()) / 2;

			const auto mid = Location(latAvg, lonAvg, altAvg);

			AddStraightPathLandmarkSegment(earth, start, mid);
			AddStraightPathLandmarkSegment(earth, mid, end);
		}
		else
		{
			delta.Position /= 2;
			delta.Orientation =
				roty_quat(GetHeadingAngle(delta.Position));// *
				rotx_quat(atan2(double(Y(delta.Position) / si::meters), double(mag(vec<Length, 2>(XZ(delta.Position)) / si::meters))));

			earth->AddLandmark(make_shared<Navigator::PathSegment>(deltaMag), startStatus.OffsetBy(delta));
		}
	}

	void AddStraightPath(Earth *earth, const shared_ptr<Navigator::Minimap> &minimap, Location start, Location end)
	{
		const auto startStatus = Status(start);

		auto delta = Pose(Status(end)).RelativeTo(Pose(startStatus));
		const auto deltaMag = mag(delta.Position);

		if (deltaMag > 16*m)
		{
			const auto latAvg = (end.GetLatitude() + start.GetLatitude()) / 2;
			const auto lonAvg = (end.GetLongitude() + start.GetLongitude()) / 2;
			const auto altAvg = (end.GetAltitude() + start.GetAltitude()) / 2;

			const auto mid = Location(latAvg, lonAvg, altAvg);

			AddStraightPath(earth, minimap, start, mid);
			AddStraightPath(earth, minimap, mid, end);
		}
		else
		{
			if (minimap)
				minimap->AddPath(start, end);

			AddStraightPathLandmarkSegment(earth, start, end);
		}
	}

	void AddTurn(Earth *earth, Location start, Location mid, Location end)
	{
		const double headingStartToMid =
			GetHeadingAngle
			(
				Pose(Status(mid)).RelativeTo(Pose(Status(start))).Position
			);
		const double headingMidToEnd =
			GetHeadingAngle
			(
				Pose(Status(end)).RelativeTo(Pose(Status(mid))).Position
			);

		const auto midStatus = Status(mid);

		const auto offset =
			Pose
			(
				0*m, Human::Height::cFemale5p, 0*m,
				//identity_quat<double>()
				roty_quat(headingStartToMid) *
				rotz_quat(headingMidToEnd - headingStartToMid)
			);

		earth->AddLandmark(make_shared<Navigator::TurnArrow>(), midStatus.OffsetBy(offset));
	}

	shared_ptr<MinimalWindow> MakeMinimalWindow(utf8 title, Color accent, unique_ptr<Widget> inner)
	{
		return make_shared<MinimalWindow>(move(title), accent, move(inner));
	}
}

Playground::Playground(Earth *earth, SimulatorViewer *viewer) :
	MovableEntity("Playground")
{
	constexpr auto inf = numeric_limits<double>::infinity();

	/*
	auto testEntity = make_shared<TestEntity>(15);
	testEntity->SetPose(Pose(0*m, 8*m, 0*m));
	AddChild(testEntity);
	*/

	auto superspace = make_shared<FreeformContainer>("Superspace");
	superspace->SetSpecifiedSize(inf*m, inf*m, inf*m);
	superspace->SetAllowUserArrangement(true);

	AddChild(superspace);

	// TODO: Figure out why resizing doesn't work even when enabled.

	auto container = make_unique<LinearContainer>(DirectionSpec::Next);
	container->SetAllowUserArrangement(true);
	container->SetDebugSizeBoxIsVisible(true);

	auto alphaSection = make_unique<Section>("Alpha Section", make_unique<Label>("Alpha", "Alpha"));
	alphaSection->SetSpecifiedStyle(StyleTag::Accent);
	container->AddWidget(move(alphaSection));
	container->AddWidget(make_unique<ProcedureButton>("Beta", [](){}, make_unique<Label>("l", "Beta")));

	auto gamma = make_unique<ScalarSlider>("Gamma");
	gamma->SetDebugSizeBoxIsVisible(true);
	container->AddWidget(move(gamma));

	superspace->AddWidget(move(container));

	//auto welcomeSign = yield_shared(new WelcomeSign());
	//superspace->AddWidget(welcomeSign);
	//welcomeSign->SetPose(0.0, 0.0, -0.75);

	/*
	shared_ptr<MediaPlayer::Player> player = make_shared<MediaPlayer::Player>();
	shared_ptr<MediaPlayer::Playlist> playlist = make_shared<MediaPlayer::Playlist>();

	playlist->insert
	(
		playlist->end(),
		{
			MediaPlayer::Track { "Judgement Day", "DragonForce", "Reaching into Infinity", 6*60 + 13 },
			MediaPlayer::Track { "Fighting of the Spirit", "S.S.H.", "BLAST FROM THE PAST", 4*60 + 10 }
		}
	);

	player->SetPlaylist(playlist);

	auto mediaPlayerPanel = make_unique<MediaPlayer::PlayerPanel>();
	mediaPlayerPanel->SetValue(player);
	auto mediaPlayerWindow = MakeSharedWindow("Multimedia Player", WebOrange, move(mediaPlayerPanel));
	superspace->AddWidget(mediaPlayerWindow);
	mediaPlayerWindow->SetPose({ 0.4*m, 0.3*m, -0.5*m }, roty_quat(-quarter_tau*(0.75)));
	*/

	/*
	auto pictureView =
		make_shared<PictureView>
		(
			"Picture",
			make_shared<FreeImagePicture>("/home/sam/Projects/kros/Kros.Sdk/Simulator/data/textures/Floor-Normal.png")
		);
	//pictureView->SetSize(10*cm, 10*cm, 10*cm);
	superspace->AddWidget(pictureView);
	pictureView->SetPose(0.0*m, 0.0*m, -1.0*m);
	*/

	/*auto expandable =
		make_shared<Expandable<utf8>>
		(
			"Expandable",
			[](auto &&s) { return make_unique<Label>("l", s); },
			[](auto &&s) { return make_unique<TextField>("t", s); }
		);
	superspace->AddWidget(expandable);
	expandable->SetPose(0.0*m, 0.0*m, -1.0*m);
	expandable->SetSize(40*cm, 40*cm, 10*cm);*/

	/*
	shared_ptr<Measurer> geoMeasurer = nullptr;

	if (auto viewerS = dynamic_cast<SimulatorViewer*>(viewer))
		geoMeasurer = viewerS->GetGeolocationMeasurer();
	*/

	/*
	shared_ptr<Widget> poseSign;

	if (geoMeasurer)
		poseSign = MakeMinimalWindow("Geolocation", MediumSeaGreen, make_unique<GeolocationSign>(geoMeasurer));
	else
		poseSign = MakeMinimalWindow("Space Pose", MediumSeaGreen, make_unique<PoseSign>(GetSpace()));

	superspace->AddWidget(poseSign);
	poseSign->SetPose({ -0.4*m, 0*m, -0.5*m }, roty_quat(quarter_tau*(0.75)));
	*/

	/*
	auto picture = make_shared<Graphics::detail::OpencvPicture>("data/Minimap-Test.png", 38.0/cm);
	auto pictureView = superspace->AddWidget(make_shared<PictureView>(picture), FreeformContainer::SizeMode::Manual);
	pictureView->SetUpscaleMode(PictureView::ScaleMode::Fill);
	pictureView->SetPose({ -0.4*m, 20*cm, -0.5*m }, roty_quat(quarter_tau*(0.75)));
	pictureView->SetSize(8*cm, 8*cm, 1*cm);
	*/

	/*
	if (geoMeasurer)
	{
		const auto minimap = make_shared<Navigator::Minimap>(geoMeasurer);

		const auto compass = superspace->AddWidget(make_shared<Navigator::Compass>(earth, minimap));
		compass->SetPose({ -0.4*m, 20*cm, -0.5*m }, roty_quat(quarter_tau*(0.75)));

		// Nintendo NY (10 Rockefeller Plaza, New York, NY 10020)
		const auto geoNyNintendo = Wgs(40.758077*degree::degrees, -73.979443*degree::degrees);

		const auto geoNyPronto = Wgs(40.757754*degree::degrees, -73.979733*degree::degrees);

		// Starbucks across from Nintendo NY (28 W 48th St, New York, NY 10036)
		const auto geoNyStarbucks = Wgs(40.757696*degree::degrees, -73.979684*degree::degrees);

		//earth->AddLandmark(make_shared<TestEntity>(),, geoNyNintendo);
		earth->AddLandmark(make_shared<TestEntity>(), geoNyStarbucks);

		AddStraightPath(earth, minimap, geoNyNintendo, geoNyPronto);
		AddStraightPath(earth, minimap, geoNyPronto, geoNyStarbucks);
		AddTurn(earth, geoNyNintendo, geoNyPronto, geoNyStarbucks);
	}
	*/

	//auto fpsSign = MakeMinimalWindow("XR UI Performance", Grey, make_unique<FpsSign>(viewer));
	//superspace->AddWidget(fpsSign);
	//fpsSign->SetPose({ 0.0*m, 0.25*m, -0.7*m }, rotx_quat(quarter_tau/2));

	/*
	auto testWidget = AddChild(make_shared<TestWidget>());
	testWidget->SetPose(0.0*m, 0.25*m, -0.7*m);
	*/

	/*
	auto emailPanel = MakeSharedWindow("Email Draft", Tomato, make_unique<EmailPanel>());
	superspace->AddWidget(emailPanel);
	emailPanel->SetPose({ 0.4*m, 0*m, -0.5*m }, roty_quat(-quarter_tau*(0.75)));
	*/
}
