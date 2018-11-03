#include "Expandable.hpp"

using namespace std;
using namespace boost::qvm;

using namespace Unicorn::Utils;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Flow;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Sources;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Xr::Widgets::Features;

Expandable::Expandable
(
	const utf8 &name,
	function<Expandable::WidgetFactory> previewFactory,
	function<Expandable::WidgetFactory> expandedFactory
) :
	Widget(name),
	mExpandedSource(false),
	mPanel(AddChildUnowned(make_unique<LinearPanel>())),
	mExpandButton
	(
		// TODO: Use unique_ptr.
		mPanel->AddWidget
		(
			make_shared<ToggleButton>
			(
				"Expand/Collapse Toggle",
				shared_ptr<Source<bool>>(&mExpandedSource, [](auto &&){})
			)
		)
	),
	mExpanded(nullptr),
	mPreviewFactory(move(previewFactory)),
	mExpandedFactory(move(expandedFactory))
{
	mExpandedSource.AddValueChangedHandler
	(
		[this](const optional<bool> &o, const optional<bool> &n)
		{ HandleExpandedChanged(*o, *n); }
	);

	// TODO: WrapperWidget
	mPanel->AddMinimumSizeChangedHandler([this](auto &&o, auto &&n) { SetMinimumSize(n); });
	mPanel->AddPreferredSizeChangedHandler([this](auto &&o, auto &&n) { SetPreferredSize(n); });
	mPanel->AddMaximumSizeChangedHandler([this](auto &&o, auto &&n) { SetMaximumSize(n); });

	mExpandButton->SetFaceWidget(mPreviewFactory());
}

void Expandable::HandleSizeChanged(const Size &oldSize, const Size &newSize)
{
	mPanel->SetSize(newSize);
}

void Expandable::HandleExpandedChanged(bool oldValue, bool newValue)
{
	if (!oldValue && newValue)
	{
		mExpanded = mExpandedFactory();

		mPanel->AddWidget(mExpanded, true);
	}
	else if (oldValue && !newValue)
	{
		mPanel->RemoveWidget(mExpanded);
		mExpanded = nullptr;
	}
}
