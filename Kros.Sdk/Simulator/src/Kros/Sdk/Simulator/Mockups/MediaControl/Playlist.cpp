#include "Playlist.hpp"

using namespace std;
using namespace Kros::Sdk::Simulator::Mockups;
using namespace Kros::Sdk::Simulator::Mockups::MediaControl;

const ActivityResource &Playlist::GetResource() const
{
	return mResource;
}
