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
