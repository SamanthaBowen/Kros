#include "Alignment.hpp"

using namespace Unicorn::Xr::Layout;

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
