#define BOOST_BIND_NO_PLACEHOLDERS

#include "Section.hpp"

#include "Unicorn/Xr/detail/Parts/Plane.hpp"

using namespace std;
using namespace std::placeholders;
using namespace boost::qvm;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr::detail::Parts;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Styling;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Containers;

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
	mInnerWidget(inner),
	mContainer(AddChildUnowned(make_unique<FilledContainer>())),
	mBack(AddChildUnowned(make_unique<Plane>(false))),
	mContainerSizeConstraintsChangedConnection(mContainer->AddSizeConstraintsChangedHandler(bind(&Section::SetSizeConstraints, this, _2)))
{
	mContainer->AddWidget(inner);
	SetSizeConstraints(mContainer->GetSizeConstraints());
}

Section::Section(utf8 name, shared_ptr<Widget> inner) :
	Widget(move(name)),
	mInnerWidget(inner.get()),
	mContainer(AddChildUnowned(make_unique<FilledContainer>())),
	mBack(AddChildUnowned(make_unique<Plane>(false))),
	mContainerSizeConstraintsChangedConnection(mContainer->AddSizeConstraintsChangedHandler(bind(&Section::SetSizeConstraints, this, _2)))
{
	mContainer->AddWidget(move(inner));
	SetSizeConstraints(mContainer->GetSizeConstraints());
}

Section::Section(utf8 name, unique_ptr<Widget> inner) :
	Widget(move(name)),
	mInnerWidget(inner.get()),
	mContainer(AddChildUnowned(make_unique<FilledContainer>())),
	mBack(AddChildUnowned(make_unique<Plane>(false))),
	mContainerSizeConstraintsChangedConnection(mContainer->AddSizeConstraintsChangedHandler(bind(&Section::SetSizeConstraints, this, _2)))
{
	mContainer->AddWidget(move(inner));
	SetSizeConstraints(mContainer->GetSizeConstraints());
}

Section::~Section()
{
}

void Section::HandleSizeChanged(const vec<Length, 3> &oldSize, const vec<Length, 3> &newSize)
{
	mContainer->SetSize(newSize);
	mBack->SetPose(Length::from_value(0), Length::from_value(0), -Z(newSize)/2);
	mBack->SetSize(XY(newSize));
}

void Section::HandleEffectiveStyleChanged(const Styling::Style &oldStyle, const Styling::Style &newStyle)
{
	mBack->SetMaterial(newStyle.Model.BackgroundMaterial);
}
