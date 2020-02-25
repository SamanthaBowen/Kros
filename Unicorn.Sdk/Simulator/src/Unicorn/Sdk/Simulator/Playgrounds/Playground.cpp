#define BOOST_BIND_NO_PLACEHOLDERS

#include "Playground.hpp"

#include <cmath>
#include <string>

#include <Unicorn/Utils/Math/Constants.hpp>
#include <Unicorn/Utils/Text/utf.hpp>
#include <Unicorn/Aux/Geolocation/Measurer.hpp>
#include <Unicorn/Aux/Geolocation/Wgs.hpp>
#include <Unicorn/Aux/Graphics/Colors/Color.hpp>
#include <Unicorn/Aux/Graphics/Colors/Rgb.hpp>

#include <Unicorn/Xr/SpatialAnchor.hpp>
#include <Unicorn/Xr/Geolocation/Earth.hpp>
#include <Unicorn/Xr/Graphics/detail/FreeImagePicture.hpp>
#include <Unicorn/Xr/Graphics/detail/OpencvPicture.hpp>
#include <Unicorn/Xr/Input/VirtualKeyboard.hpp>
#include <Unicorn/Xr/Input/TestKeyboardBehavior.hpp>

#include <Unicorn/Xr/Reference/HumanScale.hpp>
#include <Unicorn/Xr/Reference/HumanDummy.hpp>
#include <Unicorn/Xr/Reference/Metric.hpp>

#include <Unicorn/Xr/Sources/AdapterSource.hpp>
#include <Unicorn/Xr/Sources/PropertySource.hpp>
#include <Unicorn/Xr/Sources/FramePolledPropertySource.hpp>
#include <Unicorn/Xr/Sources/UntieSource.hpp>

#include <Unicorn/Xr/Widgets/ButtonBase.hpp>
#include <Unicorn/Xr/Widgets/Expandable.hpp>
#include <Unicorn/Xr/Widgets/Section.hpp>
#include <Unicorn/Xr/Widgets/TextCaret.hpp>
#include <Unicorn/Xr/Widgets/TestWidget.hpp>

#include <Unicorn/Xr/Widgets/Containers/FreeformContainer.hpp>
#include <Unicorn/Xr/Widgets/Containers/LinearContainer.hpp>
#include <Unicorn/Xr/Widgets/Containers/Grid3dContainer.hpp>
#include <Unicorn/Xr/Widgets/Containers/BookContainer.hpp>
#include <Unicorn/Xr/Widgets/Containers/ScrollableContainer.hpp>

#include <Unicorn/Xr/Widgets/Features/Label.hpp>
#include <Unicorn/Xr/Widgets/Features/PictureView.hpp>
#include <Unicorn/Xr/Widgets/Features/ProcedureButton.hpp>
#include <Unicorn/Xr/Widgets/Features/RangeSlider.hpp>
#include <Unicorn/Xr/Widgets/Features/ScalarSlider.hpp>
#include <Unicorn/Xr/Widgets/Features/Table.hpp>
#include <Unicorn/Xr/Widgets/Features/TextField.hpp>
#include <Unicorn/Xr/Widgets/Features/TextLineField.hpp>
#include <Unicorn/Xr/Widgets/Features/ToggleButton.hpp>

#include <Unicorn/Xr/Tests/TestEntity.hpp>

#include "Unicorn/Sdk/Simulator/Viewers/DesktopViewer.hpp"
#include "Unicorn/Sdk/Simulator/Viewers/OpenvrViewer.hpp"

#include "Unicorn/Sdk/Simulator/Mockups/BookPanel.hpp"
#include "Unicorn/Sdk/Simulator/Mockups/EmailPanel.hpp"

#include "Unicorn/Sdk/Simulator/Mockups/Carousel/CarouselHandle.hpp"
#include "Unicorn/Sdk/Simulator/Mockups/Carousel/CarouselTrack.hpp"

#include "Unicorn/Sdk/Simulator/Mockups/MediaPlayer/PlaylistTable.hpp"
#include "Unicorn/Sdk/Simulator/Mockups/MediaPlayer/PlayerPanel.hpp"

#include "Unicorn/Sdk/Simulator/Mockups/Navigator/Compass.hpp"
#include "Unicorn/Sdk/Simulator/Mockups/Navigator/Minimap.hpp"
#include "Unicorn/Sdk/Simulator/Mockups/Navigator/PathSegment.hpp"
#include "Unicorn/Sdk/Simulator/Mockups/Navigator/TurnArrow.hpp"

#include "FpsSign.hpp"
#include "GeolocationSign.hpp"
#include "PoseSign.hpp"
#include "WelcomeSign.hpp"

using namespace std;
using namespace std::placeholders;

using namespace boost::qvm;
using namespace boost::units;

using namespace Unicorn::Utils;
using namespace Unicorn::Utils::Math;
using namespace Unicorn::Utils::ObservableContainers;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Aux::Geolocation;
using namespace Unicorn::Aux::Graphics::Colors;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Geolocation;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Gestures;
using namespace Unicorn::Xr::Graphics;
using namespace Unicorn::Xr::Graphics::detail;
using namespace Unicorn::Xr::Input;
using namespace Unicorn::Xr::Reference;
using namespace Unicorn::Xr::Sources;
using namespace Unicorn::Xr::Styling;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Xr::Widgets::Features;
using namespace Unicorn::Xr::Tests;

using namespace Unicorn::Sdk::Simulator;
using namespace Unicorn::Sdk::Simulator::Mockups;
using namespace Unicorn::Sdk::Simulator::Mockups::Carousel;
using namespace Unicorn::Sdk::Simulator::Playgrounds;
using namespace Unicorn::Sdk::Simulator::Viewers;

using GeoOrientation = Unicorn::Aux::Geolocation::Orientation;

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
		const auto startStatus = Status(start, GeoOrientation());

		auto delta = Pose(Status(end, GeoOrientation())).RelativeTo(Pose(startStatus));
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
		const auto startStatus = Status(start, GeoOrientation());

		auto delta = Pose(Status(end, GeoOrientation())).RelativeTo(Pose(startStatus));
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
			minimap->AddPath(start, end);
			AddStraightPathLandmarkSegment(earth, start, end);
		}
	}

	void AddTurn(Earth *earth, Location start, Location mid, Location end)
	{
		const double headingStartToMid =
			GetHeadingAngle
			(
				Pose(Status(mid, GeoOrientation())).RelativeTo(Pose(Status(start, GeoOrientation()))).Position
			);
		const double headingMidToEnd =
			GetHeadingAngle
			(
				Pose(Status(end, GeoOrientation())).RelativeTo(Pose(Status(mid, GeoOrientation()))).Position
			);

		const auto midStatus = Status(mid, GeoOrientation());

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
	
	constexpr Color FromRgb(Rgb<float> relative)
	{
		return
			{
				relative.R,
				relative.G,
				relative.B
			};
	}
	
	constexpr auto DogerBlue		= FromRgb(Rgb<uint8_t>(0x1E, 0x90, 0xFF));
	constexpr auto MediumSeaGreen	= FromRgb(Rgb<uint8_t>(0x3C, 0xB3, 0x71));
	constexpr auto Tomato			= FromRgb(Rgb<uint8_t>(0xFF, 0x63, 0x47));
	constexpr auto WebOrange		= FromRgb(Rgb<uint8_t>(0xFF, 0xA5, 0x00));
	constexpr auto WebViolet		= FromRgb(Rgb<uint8_t>(0xEE, 0x82, 0xEE));
	constexpr auto Grey				= FromRgb(Rgb<uint8_t>(0x80, 0x80, 0x80));
	
	shared_ptr<Widget> MakeSharedWindow(utf8 title, Color accent, unique_ptr<Widget> inner)
	{
		auto result = make_shared<LinearContainer>(DirectionSpec::NextLine);
		result->SetSpecifiedStyle
		(
			StyleBlock
			{
				ColorStyleSpec
				{
					ColoraSpec::Unspecified,	// Foreground
					ColoraSpec::Unspecified,	// Background
					Colora(accent)				// Accent
				},
				BoxingStyleSpec { BoxThicknessSpec::Unspecified, Styling::BoxThickness(0*cm) }
			}
		);
		
		{
			auto titleLabel = make_unique<Label>("Window Title Label", title);
			titleLabel->SetSpecifiedStyle
			(
				StyleBlock
				{
					BoxingStyleSpec
					{
						BoxThicknessSpec::Unspecified,											// Margin
						LogicalBoxThickness { { 2*cm, 2*cm }, { 1*cm, 1*cm }, { 0*cm, 0*cm } },	// Padding
					}
				}
			);
			
			auto titleSection = make_unique<Section>("Window Title Section", unique_ptr<Widget>(move(titleLabel)));
			titleSection->SetSpecifiedStyle
			(
				StyleSpec
				{
					{ StyleTag::Accent },
					StyleBlock { TextStyleSpec { 4*cm } }
				}
			);
			
			result->AddWidget(move(titleSection), LinearContainer::AcrossSizeMode::Max);
		}
		
		inner->SetSpecifiedStyle
		(
			StyleBlock
			{
				BoxingStyleSpec
				{
					BoxThicknessSpec::Unspecified,													// Margin
					LogicalBoxThickness { { 2*cm, 2*cm }, { 0*cm, 2*cm }, { (1/32.0)*cm, 0*cm } },	// Padding
				}
			}
		);
		
		result->AddWidget(move(inner), LinearContainer::AlongSizeMode::Max);
		
		return result;
	}

	unique_ptr<SpatialAnchor> CreateAnchoredCarouselTrack(AxisPlane axisPlane, Space positionAnchor, Space orientationAnchor)
	{
		auto anchor = make_unique<SpatialAnchor>(positionAnchor, orientationAnchor, orientationAnchor, orientationAnchor);
		anchor->SetInnerEntity(make_unique<CarouselTrack>(axisPlane, Human::ThumbTipReach::cRoughAvg, 8));
		return anchor;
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

	auto superspace = make_shared<FreeformContainer>();
	superspace->SetSize(inf*m, inf*m, inf*m);
	superspace->SetAllowUserArrangement(true);

	AddChild(superspace);

	auto viewerSpace = viewer->GetSpace();
	auto space = GetSpace();
	AddChild(CreateAnchoredCarouselTrack(AxisPlane::XZ, viewerSpace, space));
	AddChild(CreateAnchoredCarouselTrack(AxisPlane::YZ, viewerSpace, space));
	AddChild(CreateAnchoredCarouselTrack(AxisPlane::XZ, viewerSpace, viewerSpace));
	AddChild(CreateAnchoredCarouselTrack(AxisPlane::YZ, viewerSpace, viewerSpace));

	{
		const auto arc = quantity<si::plane_angle>::from_value(tau/16);
		auto anchor = make_unique<SpatialAnchor>(viewerSpace, space, space, space);

		{
			auto handle = make_unique<CarouselHandle>(Human::ThumbTipReach::cRoughAvg, arc, 2);
			handle->SetPose(Length::from_value(0), Length::from_value(0), -Human::ThumbTipReach::cRoughAvg);
			anchor->SetInnerEntity(move(handle));
		}

		AddChild(move(anchor));
	}

	//auto welcomeSign = yield_shared(new WelcomeSign());
	//superspace->AddWidget(welcomeSign);
	//welcomeSign->SetPose(0.0, 0.0, -0.75);

	/*
	auto keyboard = make_shared<VirtualKeyboard>();
	superspace->AddWidget(keyboard);
	keyboard->SetPose(Pose(0.0*m, -0.25*m, -0.75*m, rotx_quat(-(1/8.0)*tau)));

	if (auto viewerS = dynamic_cast<SimulatorViewer*>(viewer))
	{
		viewerS->AddTextInputMethod
		(
			make_shared<BasicTextInputMethod>(keyboard, make_shared<TestKeyboardBehavior>())
		);
	}
	*/

	/*
	utf8 text =
		"0123456789ABCDEF" "\n"
		"1              E" "\n"
		"2 +----------+ D" "\n"
		"3 | MUSIC 07 | C" "\n"
		"4 | -------- | B" "\n"
		"5 | 0 Do 000 | A" "\n"
		"6 | 1 Re 001 | 9" "\n"
		"7 | 2 Me 010 | 8" "\n"
		"8 | 3 Fa 011 | 7" "\n"
		"9 | 4 So 100 | 6" "\n"
		"A | 5 La 101 | 5" "\n"
		"B | 6 Te 110 | 4" "\n"
		"C | 7 Xx 111 | 3" "\n"
		"D +----------+ 2" "\n"
		"E              1" "\n"
		"FEDCBA9876543210";
	*/

	/*
	utf8 text =
		"  # Interesting Unimportant Text #   " "\n"
		"" "\n"
		"    This text is very unimportant but" "\n"
		"interesting. It's so interesting, in " "\n"
		"fact, that you should pretend that   " "\n"
		"it's very important. So important,   " "\n"
		"that you would take the time to read " "\n"
		"it when you should be doing thing    " "\n"
		"that are actually important.         " "\n"
		"    I briefly considered using a     " "\n"
		"Lorem Ipsum generator. But actual    " "\n"
		"English text gives a better idea of  " "\n"
		"how things will be displayed, but I  " "\n"
		"think you've got the idea at this    " "\n"
		"point.                               " "\n"
		"" "\n"
		"    \"In publishing and graphic       " "\n"
		"design, lorem ipsum is a placeholder " "\n"
		"text used to demonstrate the visual  " "\n"
		"form of a document without relying on" "\n"
		"meaningful content (also called      " "\n"
		"greeking).\" - Wikipedia              " "\n"
		"    This text is very unimportant but" "\n"
		"interesting. It's so interesting, in " "\n"
		"fact, that you should pretend that   " "\n"
		"it's very important. So important,   " "\n"
		"that you would take the time to read " "\n"
		"it when you should be doing thing    " "\n"
		"that are actually important.         ";
	*/

	utf8 text =
		"# Welcome to Unicorn SDK Simulator #" "\n"
		"" "\n"
		"## Credits ##" "\n"
		"" "\n"
		"The Milky Way panorama" "\n"
		"  ESO/S. Brunier" "\n"
		"" "\n"
		"# Interesting Unimportant Text #" "\n"
		"" "\n"
		"    This text is very unimportant but" "\n"
		"interesting. It's so interesting, in " "\n"
		"fact, that you should pretend that   " "\n"
		"it's very important. So important,   " "\n"
		"that you would take the time to read " "\n"
		"it when you should be doing thing    " "\n"
		"that are actually important.         " "\n"
		"    I briefly considered using a     " "\n"
		"Lorem Ipsum generator. But actual    " "\n"
		"English text gives a better idea of  " "\n"
		"how things will be displayed, but I  " "\n"
		"think you've got the idea at this    " "\n"
		"point.                               " "\n"
		"" "\n"
		"    \"In publishing and graphic       " "\n"
		"design, lorem ipsum is a placeholder " "\n"
		"text used to demonstrate the visual  " "\n"
		"form of a document without relying on" "\n"
		"meaningful content (also called      " "\n"
		"greeking).\" - Wikipedia              " "\n"
		"    This text is very unimportant but" "\n"
		"interesting. It's so interesting, in " "\n"
		"fact, that you should pretend that   " "\n"
		"it's very important. So important,   " "\n"
		"that you would take the time to read " "\n"
		"it when you should be doing thing    " "\n"
		"that are actually important.         ";

	{
		auto scrollableContainer = make_unique<ScrollableContainer>();
		scrollableContainer->SetSecondaryScrollBarVisibility(ScrollableContainer::ScrollBarVisibility::Always);
		//scrollableContainer->SetTertiaryScrollBarVisibility(ScrollableContainer::ScrollBarVisibility::Never);
		
		//auto textStack = make_shared<LinearContainer>(DirectionSpec::Back);
		/*
		textStack->AddWidget(make_shared<Label>("l0", text));
		textStack->AddWidget(make_shared<Label>("l1", text));
		textStack->AddWidget(make_shared<Label>("l2", text));
		textStack->AddWidget(make_shared<Label>("l3", text));
		textStack->AddWidget(make_shared<Label>("l4", text));
		textStack->AddWidget(make_shared<Label>("l5", text));
		textStack->AddWidget(make_shared<Label>("l6", text));
		textStack->AddWidget(make_shared<Label>("l7", text));
		scrollableContainer->SetWidget(textStack);
		*/
		
		{
			auto label = make_unique<Label>("l", move(text));
			label->SetAlignment(Xr::Layout::Alignment::TextStartCenter);
			
			scrollableContainer->SetWidget(move(label));
		}
		
		auto scrollableContainerWindow = MakeSharedWindow("Scrollable Container Test", DogerBlue, move(scrollableContainer));
		
		superspace->AddWidget(scrollableContainerWindow, FreeformContainer::SizeMode::Manual);
		scrollableContainerWindow->SetPose(Pose(0.0*m, 0.0*m, -0.75*m));
		scrollableContainerWindow->SetSize(20*cm, 15*cm, 4*cm);
		// TODO: When resizable along the Z-axis, have Frame piece to resize along Z become visible.
	}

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
			make_shared<FreeImagePicture>("/home/sam/Projects/unicorn/Unicorn.Sdk/Simulator/data/textures/Floor-Normal.png")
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

	shared_ptr<Measurer> geoMeasurer = nullptr;

	if (auto viewerS = dynamic_cast<OpenvrViewer*>(viewer))
		geoMeasurer = viewerS->GetGeolocationMeasurer();
	else if (auto viewerS = dynamic_cast<DesktopViewer*>(viewer))
		geoMeasurer = viewerS->GetGeolocationMeasurer();

	shared_ptr<Widget> poseSign;

	if (geoMeasurer)
		poseSign = MakeSharedWindow("Geolocation", MediumSeaGreen, make_unique<GeolocationSign>(geoMeasurer));
	else
		poseSign = MakeSharedWindow("Space Pose", MediumSeaGreen, make_unique<PoseSign>());

	superspace->AddWidget(poseSign);
	poseSign->SetPose({ -0.4*m, 0*m, -0.5*m }, roty_quat(quarter_tau*(0.75)));

	/*
	auto picture = make_shared<Graphics::detail::OpencvPicture>("data/Unicorn-Minimap-Test.png", 38.0/cm);
	auto pictureView = superspace->AddWidget(make_shared<PictureView>(picture), FreeformContainer::SizeMode::Manual);
	pictureView->SetUpscaleMode(PictureView::ScaleMode::Fill);
	pictureView->SetPose({ -0.4*m, 20*cm, -0.5*m }, roty_quat(quarter_tau*(0.75)));
	pictureView->SetSize(8*cm, 8*cm, 1*cm);
	*/

	/*
	if (geoMeasurer)
	{
		const auto minimap = yield_shared(new Navigator::Minimap(geoMeasurer));

		const auto compass = superspace->AddWidget(yield_shared(new Navigator::Compass(earth, minimap)));
		compass->SetPose({ -0.4*m, 20*cm, -0.5*m }, roty_quat(quarter_tau*(0.75)));

		// Nintendo NY (10 Rockefeller Plaza, New York, NY 10020)
		const auto geoNyNintendo = Wgs(40.758077*degree::degrees, -73.979443*degree::degrees);

		const auto geoNyPronto = Wgs(40.757754*degree::degrees, -73.979733*degree::degrees);

		// Starbucks across from Nintendo NY (28 W 48th St, New York, NY 10036)
		const auto geoNyStarbucks = Wgs(40.757696*degree::degrees, -73.979684*degree::degrees);

		//earth->AddLandmark(yield_shared(new TestEntity()), geoNyNintendo);
		earth->AddLandmark(yield_shared(new TestEntity()), geoNyStarbucks);

		AddStraightPath(earth, minimap, geoNyNintendo, geoNyPronto);
		AddStraightPath(earth, minimap, geoNyPronto, geoNyStarbucks);
		AddTurn(earth, geoNyNintendo, geoNyPronto, geoNyStarbucks);
	}
	*/

	auto fpsSign = MakeSharedWindow("XR Performance", Grey, make_unique<FpsSign>(viewer));
	superspace->AddWidget(fpsSign);
	fpsSign->SetPose({ 0.0*m, 0.25*m, -0.7*m }, rotx_quat(quarter_tau/2));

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
