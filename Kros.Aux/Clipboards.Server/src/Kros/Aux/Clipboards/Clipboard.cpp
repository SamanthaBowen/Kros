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

#include "Clipboard.hpp"

using namespace std;
using namespace Kros::Utils::Text;
using namespace Kros::Aux::Clipboards;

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
