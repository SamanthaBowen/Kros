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

#include "Alignment.hpp"

using namespace Kros::XrUi::Layout;

const Alignment Alignment::TextStartCenter =
	Alignment
	(
		AlignmentMode::AutoLogical,
		{
			LinearAlignment::Start,
			LinearAlignment::Start,
			LinearAlignment::Center
		}
	);

const Alignment Alignment::TextStartBack =
	Alignment
	(
		AlignmentMode::AutoLogical,
		{
			LinearAlignment::Start,
			LinearAlignment::Start,
			LinearAlignment::End
		}
	);

const Alignment Alignment::TextEndCenter =
	Alignment
	(
		AlignmentMode::AutoLogical,
		{
			LinearAlignment::End,
			LinearAlignment::End,
			LinearAlignment::Center
		}
	);

const Alignment Alignment::TextEndBack =
	Alignment
	(
		AlignmentMode::AutoLogical,
		{
			LinearAlignment::End,
			LinearAlignment::End,
			LinearAlignment::End
		}
	);

const Alignment Alignment::CenterCenter =
	Alignment
	(
		AlignmentMode::XYZ,
		{
			LinearAlignment::Center,
			LinearAlignment::Center,
			LinearAlignment::Center
		}
	);

const Alignment Alignment::CenterBack =
	Alignment
	(
		AlignmentMode::XYZ,
		{
			LinearAlignment::Center,
			LinearAlignment::Center,
			LinearAlignment::Start
		}
	);

const Alignment Alignment::CenterStartBack =
	Alignment
	(
		AlignmentMode::XYZ,
		{
			LinearAlignment::Start,
			LinearAlignment::Center,
			LinearAlignment::Start
		}
	);

const Alignment Alignment::CenterEndBack =
	Alignment
	(
		AlignmentMode::XYZ,
		{
			LinearAlignment::End,
			LinearAlignment::Center,
			LinearAlignment::Start
		}
	);
