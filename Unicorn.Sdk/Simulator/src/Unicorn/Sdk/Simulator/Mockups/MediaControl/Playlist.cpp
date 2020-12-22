#include "Playlist.hpp"

using namespace std;
using namespace Unicorn::Sdk::Simulator::Mockups;
using namespace Unicorn::Sdk::Simulator::Mockups::MediaControl;

const ActivityResource &Playlist::GetResource() const
{
	return mResource;
}
