#include "Container.hpp"

using namespace std;

using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Containers;

void Container::AddWidgetImpl(shared_ptr<Widget> widget)
{
	if (!mCellsByWidget.count(widget))
	{
		mCellsByWidget[widget] = AddChild(yield_shared(new Cell(widget)));
		HandleWidgetAdd(widget);
		mWidgetAdded(widget);
	}
}

bool Container::RemoveWidget(shared_ptr<Widget> widget)
{
	if (mCellsByWidget.count(widget))
	{
		HandleWidgetRemove(widget);

		mCellsByWidget.erase(widget);
		mWidgetRemoved(widget);
		return true;
	}
	else
		return false;
}

const unordered_map<std::shared_ptr<Widget>, std::shared_ptr<Cell>> &Container::GetCellsByWidget() const
{
	return mCellsByWidget;
}
