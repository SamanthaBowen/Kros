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
