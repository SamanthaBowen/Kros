#include "Expandable.hpp"

using namespace std;
using namespace boost::qvm;

using namespace Kros::Utils;
using namespace Kros::Utils::Text;

using namespace Kros::XrUi;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Sources;
using namespace Kros::XrUi::Widgets;
using namespace Kros::XrUi::Widgets::Containers;
using namespace Kros::XrUi::Widgets::Features;

Expandable::Expandable
(
	utf8 name,
	function<Expandable::WidgetFactory> previewFactory,
	function<Expandable::WidgetFactory> expandedFactory
) :
	WrapperWidget(move(name)),
	mExpandedSource(false),
	mExpandButton
	(
		// TODO: Use unique_ptr.
		mInnerWidget->AddWidget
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

	mExpandButton->SetFaceWidget(mPreviewFactory());
}

void Expandable::HandleExpandedChanged(bool oldValue, bool newValue)
{
	if (!oldValue && newValue)
	{
		mExpanded = mExpandedFactory();

		mInnerWidget->AddWidget(mExpanded, true);
	}
	else if (oldValue && !newValue)
	{
		mInnerWidget->RemoveWidget(mExpanded);
		mExpanded = nullptr;
	}
}
