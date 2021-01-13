#define BOOST_MOVE_USE_STANDARD_LIBRARY_MOVE

#include "MediaControlStatus.hpp"

#include <Kros/XrUi/Sources/FallbackedSource.hpp>
#include <Kros/XrUi/Sources/PropertySource.hpp>
#include <Kros/XrUi/Sources/SubpropertySource.hpp>

#include <Kros/XrUi/Widgets/Features/ProcedureButton.hpp>
#include <Kros/XrUi/Widgets/Features/ScalarSlider.hpp>
#include <Kros/XrUi/Widgets/Features/ToggleButton.hpp>

#include "Kros/Sdk/Simulator/Mockups/MediaControl/PlayerControl.hpp"
#include "Kros/Sdk/Simulator/Mockups/MediaControl/TrackSource.hpp"
#include "Kros/Sdk/Simulator/Reference/Colors.hpp"
#include "Kros/Sdk/Simulator/Viewers/SimulatorViewer.hpp"

using namespace std;
using namespace std::placeholders;
using namespace Kros::Utils::Text;

using namespace Kros::XrUi;
using namespace Kros::XrUi::Reference;
using namespace Kros::XrUi::Sources;
using namespace Kros::XrUi::Styling;
using namespace Kros::XrUi::Widgets;
using namespace Kros::XrUi::Widgets::Containers;
using namespace Kros::XrUi::Widgets::Features;

using namespace Kros::Sdk::Simulator::Mockups;
using namespace Kros::Sdk::Simulator::Mockups::MediaControl;
using namespace Kros::Sdk::Simulator::Mockups::Statuses;
using namespace Kros::Sdk::Simulator::Reference;
using namespace Kros::Sdk::Simulator::Viewers;

namespace
{
	template <typename T, typename U>
	shared_ptr<Source<T>> MakeFallbackedSource(shared_ptr<Source<T>> mainSource, U &&fallbackValue)
	{
		return make_shared<FallbackedSource<T>>(move(mainSource), forward<U>(fallbackValue));
	}
}

MediaControlStatus::MediaControlStatus(SimulatorViewer *viewer) :
	StatusSection("Media Control Status", WebOrange)
{
	const auto playerSource =
		make_shared<PropertySource<shared_ptr<Player>>>
		(
			bind(&SimulatorViewer::GetPlayer, viewer),
			bind(&SimulatorViewer::SetPlayer, viewer, _1),
			[viewer] (auto &&handler) { return viewer->AddPlayerChangedHandler(move(handler)); }
		);

	const auto playlistSource =
		MakeSubpropertySource(playerSource, &Player::GetPlaylist, &Player::SetPlaylist, &Player::AddPlaylistChangedHandler);

	const shared_ptr<Source<Playlist::const_iterator>> currentTrackIterS =
		MakeSubpropertySource(playerSource, &Player::GetCurrentTrackIterator, &Player::SetCurrentTrackIterator, &Player::AddCurrentTrackChangedHandler);

	const shared_ptr<Source<const Track *>> currentTrackS =
		make_shared<TrackSource>(playlistSource, currentTrackIterS);

	auto container = make_unique<LinearContainer>(DirectionSpec::NextLine);

	{
		auto currentTrackDisplay = make_unique<LinearContainer>(DirectionSpec::NextLine);

		{
			auto artistSource = MakeFallbackedSource<utf8>(MakeSubpropertySource(currentTrackS, &Track::GetArtist, nullptr, nullptr), "---");
			currentTrackDisplay->AddWidget(make_unique<Label>("Artist", move(artistSource)));
		}

		{
			auto titleSource = MakeFallbackedSource<utf8>(MakeSubpropertySource(currentTrackS, &Track::GetTitle, nullptr, nullptr), "---");
			currentTrackDisplay->AddWidget(make_unique<Label>("Title", move(titleSource)));
		}

		auto playlistButton =
			make_unique<ProcedureButton>
			(
				"Playlist Button",
				MakeSubpropertySource
				(
					playlistSource,
					[viewer](auto &&playlist) -> function<void ()>
					{
						return [viewer, playlist { move(playlist) }]() { viewer->GetStation()->CreateActivityWindow(playlist->GetResource()); };
					},
					nullptr,
					nullptr
				),
				move(currentTrackDisplay)
			);
		playlistButton->SetSpecifiedStyle(StyleTag::Accent);

		container->AddWidget(move(playlistButton));
	}

	container->AddWidget(make_unique<Section>(make_unique<PlayerControl>(playerSource)));

	SetInnerWidget(move(container));
}
