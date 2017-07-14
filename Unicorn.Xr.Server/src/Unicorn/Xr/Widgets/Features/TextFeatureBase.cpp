#include "TextFeatureBase.hpp"
#include "Unicorn/Xr/Widgets/TextCaret.hpp"

using namespace std;

using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Features;

void TextFeatureBase::UpdateCarets()
{
	for (auto &&caret : mCarets)
		caret->UpdatePosition();
}
