#include "CameraInfo.hpp"

using namespace std;
using namespace std::filesystem;
using namespace boost::qvm;
using namespace boost::units;
using namespace Unicorn::Utils::Text;
using namespace Unicorn::Aux;

using namespace Unicorn::Sdk::Simulator;

CameraInfo::CameraInfo
(
	std::shared_ptr<Media::SourcePin> rawSource,
	CameraOrientation orientation,
	CameraProfile &&profile
) :
	mRawSource(move(rawSource)),
	mOrientation(orientation),
	mProfile(move(profile))
{
}
