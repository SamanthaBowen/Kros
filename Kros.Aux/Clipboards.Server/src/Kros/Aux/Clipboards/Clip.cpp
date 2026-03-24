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

#include "Clip.hpp"

using namespace std;
using namespace std::chrono;

using namespace Kros::Utils::Text;
using namespace Kros::Aux::Clipboards;

Clip::Clip(const any_text &obj)
{
	mTimeCreated = steady_clock::now();
	mValue = obj;
}

optional<utf8> Clip::GetValue() const
{
	return mValue;
}
