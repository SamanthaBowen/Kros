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

#ifndef Kros_Aux_X11_detail_VisualGroup
#define Kros_Aux_X11_detail_VisualGroup

#include <vector>

#include "../Visuals/Visual.hpp"

namespace Kros::Aux::X11
{
	class Server;

	namespace LowProtocol
	{
		class BlobReader;
		class BlobWriter;
	}

	namespace detail
	{
		class VisualGroup
		{
			friend class X11::Server;

			public:
				void Write(LowProtocol::BlobWriter &writer) const;
			private:
				uint8_t mDepth;
				uint8_t mPad0;
				uint8_t mPad1[4];
				std::vector<Visual*> mVisuals;
		};
	}
}

#endif
