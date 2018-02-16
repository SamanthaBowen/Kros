#include "MediaPlaylistTable.hpp"

#include "Unicorn/Xr/Flow/ContentDirection.hpp"

#include "Unicorn/Xr/Sources/PropertySource.hpp"

#include "Unicorn/Xr/Widgets/Features/Label.hpp"
#include "Unicorn/Xr/Widgets/Features/Table.hpp"
#include "Unicorn/Xr/Widgets/Features/TextField.hpp"
#include "Unicorn/Xr/Widgets/Features/TextLineField.hpp"

using namespace std;
using namespace boost::qvm;

using namespace Unicorn::Utils;
using namespace Unicorn::Utils::ObservableContainers;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Flow;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Gestures;
using namespace Unicorn::Xr::Sources;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Xr::Widgets::Features;
using namespace Unicorn::Xr::Tests;

namespace
{
	utf8 FromTimeToString(double time)
	{
		int minutes = time / 60;
		int seconds = fmod(time, 60);

		return
			((minutes < 10) ? ("0" + to_string(minutes)) : to_string(minutes)) +
			":" +
			((seconds < 10) ? ("0" + to_string(seconds)) : to_string(seconds));
	}

	shared_ptr<AdapterSource<utf8>> AdaptToString(shared_ptr<Source<double>> source)
	{
		return
			make_shared<AdapterSource<utf8>>
			(
				source,
				&FromTimeToString,
				nullptr
			);
	}
}

MediaPlaylistTable::MediaPlaylistTable() :
	Table("Media Playlist Table")
{
	AddAttribute
	(
		"Title",
		[](const Track &track)
		{
			return make_shared<PropertySource<utf8>>([track](){ return track.Title; }, nullptr, nullptr);
		},
		[](auto &&source)
		{
			return yield_shared(new Label(source));
		}
	);
	AddAttribute
	(
		"Length",
		[](const Track &track)
		{
			return make_shared<PropertySource<double>>([track](){ return track.Length; }, nullptr, nullptr);
		},
		[](auto &&source)
		{
			return yield_shared(new Label(AdaptToString(source)));
		}
	);
	AddAttribute
	(
		"Artist",
		[](const Track &track)
		{
			return make_shared<PropertySource<utf8>>([track](){ return track.Artist; }, nullptr, nullptr);
		},
		[](auto &&source)
		{
			return yield_shared(new Label(source));
		}
	);
	AddAttribute
	(
		"Album",
		[](const Track &track)
		{
			return make_shared<PropertySource<utf8>>([track](){ return track.Album; }, nullptr, nullptr);
		},
		[](auto &&source)
		{
			return yield_shared(new Label(source));
		}
	);
}
