#include "Clip.hpp"

#include <boost/date_time/posix_time/posix_time_types.hpp>

using namespace boost;
using namespace boost::posix_time;

using namespace Unicorn::Utils::Text;
using namespace Unicorn::Aux::Clipboards;

Clip::Clip(const any_text &obj)
{
	mTimeCreated = microsec_clock::universal_time();
	mValue = obj;
}

boost::optional<utf8> Clip::GetValue()
{
	return mValue;
}
