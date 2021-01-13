#include "Clipboard.hpp"

using namespace std;
using namespace Unicorn::Utils::Text;
using namespace Unicorn::Aux::Clipboards;

bool Clipboard::TimeCreatedLess::operator()(const unique_ptr<Clip> &lhs, const unique_ptr<Clip> &rhs) const
{
	return lhs->GetTimeCreated() < rhs->GetTimeCreated();
}

const multiset<unique_ptr<Clip>, Clipboard::TimeCreatedLess> &Clipboard::GetClips()
{
	return mClips;
}

const Clip *Clipboard::GetPrimaryClip()
{
	if (mClips.size())
		return mClips.rbegin()->get();
	else
		return nullptr;
}

const Clip *Clipboard::CreateClip(const any_text &obj)
{
	// TODO: Keep history, but clean out old ones.
	mClips.clear();
	return mClips.insert(unique_ptr<Clip>(new Clip(obj)))->get();
}
