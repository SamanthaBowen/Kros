#include "InsertAtDelta.hpp"

using namespace Kros::Utils::Text;

using namespace Kros::XrUi::Commands;
using namespace Kros::XrUi::Widgets::Features;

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
