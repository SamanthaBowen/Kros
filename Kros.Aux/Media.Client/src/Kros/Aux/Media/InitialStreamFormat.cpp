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

#include "InitialStreamFormat.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Aux::Media;

InitialStreamFormat::InitialStreamFormat() :
	StreamFormat({})
{
}

poly_flyweight<StreamFormat> InitialStreamFormat::GetElementFormat(Element element) const
{
	return InitialStreamFormat(); // TODO: Rename to BlankStream, or EmptyStream, or something else?
}
