#define BOOST_BIND_NO_PLACEHOLDERS

#include "Section.hpp"
#include "Kros/XrUi/detail/Parts/Plane.hpp"

using namespace std;
using namespace std::placeholders;
using namespace boost::qvm;
using namespace Kros::Utils::Text;

using namespace Kros::XrUi::detail::Parts;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Styling;
using namespace Kros::XrUi::Widgets;
using namespace Kros::XrUi::Widgets::Containers;

Section::Section() :
	Section("Section")
{
}

Section::Section(utf8 name) :
	Widget(move(name)),
	mContainer(AddChildUnowned(make_unique<FilledContainer>())),
	mInnerWidget(nullptr),
	mBack(AddChildUnowned(make_unique<Plane>(false))),
	mContainerSizeConstraintsChangedConnection(mContainer->AddSizeConstraintsChangedHandler([this] (auto &&o, auto &&n) { SetSizeConstraints(n); }))
{
	mContainer->SetSpecifiedStyle(StyleBlock { LayoutStyleSpec { SizeSpec::Auto, BoxThicknessSpec::Zero, BoxThicknessSpec::Zero } });

	SetSizeConstraints(mContainer->GetSizeConstraints());
}

Section::Section(Widget *inner) :
	Section("Section", inner)
{
}

Section::Section(shared_ptr<Widget> inner) :
	Section("Section", move(inner))
{
}

Section::Section(unique_ptr<Widget> inner) :
	Section("Section", move(inner))
{
}

Section::Section(utf8 name, Widget *inner) :
	Widget(move(name)),
	mContainer(AddChildUnowned(make_unique<FilledContainer>())),
	mInnerWidget(nullptr),
	mBack(AddChildUnowned(make_unique<Plane>(false))),
	mContainerSizeConstraintsChangedConnection(mContainer->AddSizeConstraintsChangedHandler([this] (auto &&o, auto &&n) { SetSizeConstraints(n); }))
{
	SetInnerWidget(inner);
	SetSizeConstraints(mContainer->GetSizeConstraints());
}

Section::Section(utf8 name, shared_ptr<Widget> inner) :
	Widget(move(name)),
	mContainer(AddChildUnowned(make_unique<FilledContainer>())),
	mInnerWidget(nullptr),
	mBack(AddChildUnowned(make_unique<Plane>(false))),
	mContainerSizeConstraintsChangedConnection(mContainer->AddSizeConstraintsChangedHandler([this] (auto &&o, auto &&n) { SetSizeConstraints(n); }))
{
	SetInnerWidget(move(inner));
	SetSizeConstraints(mContainer->GetSizeConstraints());
}

Section::Section(utf8 name, unique_ptr<Widget> inner) :
	Widget(move(name)),
	mContainer(AddChildUnowned(make_unique<FilledContainer>())),
	mInnerWidget(nullptr),
	mBack(AddChildUnowned(make_unique<Plane>(false))),
	mContainerSizeConstraintsChangedConnection(mContainer->AddSizeConstraintsChangedHandler([this] (auto &&o, auto &&n) { SetSizeConstraints(n); }))
{
	SetInnerWidget(move(inner));
	SetSizeConstraints(mContainer->GetSizeConstraints());
}

Section::~Section()
{
}

void Section::SetInnerWidget(Widget *innerWidget)
{
	if (mInnerWidget)
		mContainer->RemoveWidget(mInnerWidget);

	mInnerWidget = innerWidget;

	if (innerWidget)
		mContainer->AddWidget(innerWidget);
}

void Section::SetInnerWidget(shared_ptr<Widget> innerWidget)
{
	if (mInnerWidget)
		mContainer->RemoveWidget(mInnerWidget);

	mInnerWidget = innerWidget.get();

	if (innerWidget)
		mContainer->AddWidget(move(innerWidget));
}

void Section::SetInnerWidget(unique_ptr<Widget> innerWidget)
{
	if (mInnerWidget)
		mContainer->RemoveWidget(mInnerWidget);

	mInnerWidget = innerWidget.get();

	if (innerWidget)
		mContainer->AddWidget(move(innerWidget));
}

void Section::HandleSizeChanged(const vec<Length, 3> &oldSize, const vec<Length, 3> &newSize)
{
	// TODO: WrapperWidget of FilledContainer
	SetArrangementSize(mContainer.get(), newSize);

	mBack->SetPose(Length::from_value(0), Length::from_value(0), -Z(newSize)/2);
	mBack->SetSize(XY(newSize));
}

void Section::HandleEffectiveStyleChanged(const Styling::Style &oldStyle, const Styling::Style &newStyle)
{
	mBack->SetMaterial(newStyle.Model.BackgroundMaterial);
}
