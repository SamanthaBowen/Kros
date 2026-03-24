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

#include "VisualGroup.hpp"

#include "Kros/Aux/X11/LowProtocol/BlobReader.hpp"
#include "Kros/Aux/X11/LowProtocol/BlobWriter.hpp"

using namespace std;
using namespace Kros::Aux::X11;
using namespace Kros::Aux::X11::detail;

/*
	X11 Format:
		uint8 Depth
		byte[1] pad0
		uint16 Visuals.length
		byte[4] pad1
		list(Visual) Visuals
*/
void VisualGroup::Write(LowProtocol::BlobWriter &writer) const
{
	writer.Write(mDepth);
	writer.Write(mPad0);
	writer.Write(uint16_t(mVisuals.size()));
	writer.Write(mPad1);

	for (auto visual : mVisuals)
		visual->Write(writer);
}
