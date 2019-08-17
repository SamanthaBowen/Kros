#include "Alignment.hpp"

using namespace Unicorn::Xr::Layout;

const Alignment Alignment::TextStart =
	Alignment
	(
		AlignmentMode::AutoLogical,
		{
			LinearAlignment::Start,
			LinearAlignment::Start,
			LinearAlignment::Center
		}
	);

const Alignment Alignment::TextEnd =
	Alignment
	(
		AlignmentMode::AutoLogical,
		{
			LinearAlignment::End,
			LinearAlignment::End,
			LinearAlignment::Center
		}
	);

const Alignment Alignment::Center =
	Alignment
	(
		AlignmentMode::XYZ,
		{
			LinearAlignment::Center,
			LinearAlignment::Center,
			LinearAlignment::Center
		}
	);

const Alignment Alignment::CenterStart =
	Alignment
	(
		AlignmentMode::XYZ,
		{
			LinearAlignment::Start,
			LinearAlignment::Center,
			LinearAlignment::Center
		}
	);

const Alignment Alignment::CenterEnd =
	Alignment
	(
		AlignmentMode::XYZ,
		{
			LinearAlignment::End,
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
