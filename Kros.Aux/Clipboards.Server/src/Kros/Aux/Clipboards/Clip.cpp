#include "Clip.hpp"

using namespace std;
using namespace std::chrono;

using namespace Unicorn::Utils::Text;
using namespace Unicorn::Aux::Clipboards;

Clip::Clip(const any_text &obj)
{
	mTimeCreated = steady_clock::now();
	mValue = obj;
}

optional<utf8> Clip::GetValue() const
{
	return mValue;
}
