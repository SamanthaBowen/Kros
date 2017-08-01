#include "ContentAlignment.hpp"

using namespace Unicorn::Xr::Flow;

const ContentAlignment ContentAlignment::TextStart =
	ContentAlignment
	(
		ContentAlignmentMode::AutoLogical,
		{
			ContentLinearPosition::Start,
			ContentLinearPosition::Start,
			ContentLinearPosition::Center
		}
	);

const ContentAlignment ContentAlignment::TextEnd =
	ContentAlignment
	(
		ContentAlignmentMode::AutoLogical,
		{
			ContentLinearPosition::End,
			ContentLinearPosition::End,
			ContentLinearPosition::Center
		}
	);

const ContentAlignment ContentAlignment::Center =
	ContentAlignment
	(
		ContentAlignmentMode::XYZ,
		{
			ContentLinearPosition::Center,
			ContentLinearPosition::Center,
			ContentLinearPosition::Center
		}
	);

const ContentAlignment ContentAlignment::CenterStart =
	ContentAlignment
	(
		ContentAlignmentMode::XYZ,
		{
			ContentLinearPosition::Start,
			ContentLinearPosition::Center,
			ContentLinearPosition::Center
		}
	);

const ContentAlignment ContentAlignment::CenterEnd =
	ContentAlignment
	(
		ContentAlignmentMode::XYZ,
		{
			ContentLinearPosition::End,
			ContentLinearPosition::Center,
			ContentLinearPosition::Center
		}
	);

const ContentAlignment ContentAlignment::CenterBack =
	ContentAlignment
	(
		ContentAlignmentMode::XYZ,
		{
			ContentLinearPosition::Center,
			ContentLinearPosition::Center,
			ContentLinearPosition::Start
		}
	);
