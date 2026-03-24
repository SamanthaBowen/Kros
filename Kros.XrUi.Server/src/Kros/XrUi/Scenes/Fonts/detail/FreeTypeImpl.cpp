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

#include "FreeTypeImpl.hpp"

#include <stdexcept>

using namespace std;
using namespace Kros::XrUi::Scenes::Fonts;
using namespace Kros::XrUi::Scenes::Fonts::detail;

namespace
{
	struct FreeTypeLibrary
	{
		FT_Library Instance;

		FreeTypeLibrary();
		~FreeTypeLibrary();
	};

	FreeTypeLibrary::FreeTypeLibrary()
	{
		const auto error = FT_Init_FreeType(&Instance);

		if (error)
			throw exception();
	}

	FreeTypeLibrary::~FreeTypeLibrary()
	{
		const auto error = FT_Done_FreeType(Instance);

		if (error)
		{
			// TODO: Log and terminate?
		}
	}
}

FT_Library detail::GetFreeTypeLibrary()
{
	static FreeTypeLibrary sLibrary;

	return sLibrary.Instance;
}
