#include "InsertAtDelta.hpp"

using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr::Commands;
using namespace Unicorn::Xr::Widgets::Features;

InsertAtDelta::InsertAtDelta(const any_text &text, const any_text_iterator &position) :
	mText(text),
	mPosition(position)
{
}

void InsertAtDelta::Apply()
{
	// TODO: Implement.
}

void InsertAtDelta::Unapply()
{
	// TODO: Implement.
}
