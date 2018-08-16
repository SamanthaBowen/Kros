#include "ScrollablePanel.hpp"

using namespace std;
using namespace boost::qvm;

using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr::Flow;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Xr::Widgets::Containers::detail;

ScrollablePanel::ScrollablePanel() :
	ScrollablePanel("Scrollable Panel")
{
}

ScrollablePanel::ScrollablePanel(const utf8 &name) :
	ScrollableContainer<Panel>(name)
{
	SetTertiaryScrollBarVisibility(ScrollBarVisibility::Never);
}

vec<Length, 2> ScrollablePanel::GetScrollPosition() const
{
	return XY(ScrollableContainer<Panel>::GetScrollPosition());
}

void ScrollablePanel::SetScrollPosition(const vec<Length, 2> &scrollPosition)
{
	ScrollableContainer<Panel>::SetScrollPosition(XY0(scrollPosition));
}

vec<Length, 2> ScrollablePanel::GetScrollWindowSize() const
{
	return XY(ScrollableContainer<Panel>::GetScrollWindowSize());
}

vec<Length, 2> ScrollablePanel::GetScrollContentSize() const
{
	return XY(ScrollableContainer<Panel>::GetScrollContentSize());
}
