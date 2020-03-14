#include "MinimalWindow.hpp"

#include <Unicorn/Aux/Graphics/Colors/Rgb.hpp>
#include <Unicorn/Xr/Reference/Metric.hpp>

using namespace std;
using namespace Unicorn::Utils::Text;
using namespace Unicorn::Aux::Graphics::Colors;

using namespace Unicorn::Xr::Reference;
using namespace Unicorn::Xr::Styling;
using namespace Unicorn::Xr::Widgets::Features;

using namespace Unicorn::Sdk::Simulator::Mockups;

namespace
{
	constexpr Color FromRgb(Rgb<float> relative)
	{
		return
			{
				relative.R,
				relative.G,
				relative.B
			};
	}

	constexpr auto Grey = FromRgb(Rgb<uint8_t>(0x80, 0x80, 0x80));
	constexpr auto tinyLen = (1/32.0)*cm;
}

MinimalWindow::MinimalWindow() :
	MinimalWindow("Unnamed Minimal Window", Grey)
{
}

MinimalWindow::MinimalWindow(utf8 title, Color accentColor) :
	MinimalWindow(move(title), accentColor, nullptr)
{
}

MinimalWindow::MinimalWindow(utf8 title, Color accentColor, unique_ptr<Widget> innerWidget) :
	Window(title, accentColor, move(innerWidget)),
	mTitle(move(title))
{
	mTitleLabel = make_unique<Label>("Window Title Label", mTitle);
	GetTitleSection()->SetInnerWidget(mTitleLabel.get());
	MakeTitleInvisible();
}

utf8 MinimalWindow::GetTitle() const
{
	return mTitle;
}

void MinimalWindow::SetTitle(utf8 title)
{
	mTitle = move(title);

	if (mTitleIsVisible)
		mTitleLabel->SetValue(mTitle);
}

void MinimalWindow::SetTitleIsVisible(bool titleIsVisible)
{
	// HACK: Rather than removing or collapsing the label, we blank the text and shrink it so that the title Section will not be of zero size.
	
	if (!mTitleIsVisible and titleIsVisible)
		MakeTitleVisible();
	else if (mTitleIsVisible and !titleIsVisible)
		MakeTitleInvisible();
}

void MinimalWindow::MakeTitleVisible()
{
	mTitleLabel->SetSpecifiedStyle
	(
		StyleBlock
		{
			BoxingStyleSpec
			{
				BoxThicknessSpec::Unspecified,											// Margin
				LogicalBoxThickness { { 2*cm, 2*cm }, { 1*cm, 1*cm }, { 0*cm, 0*cm } },	// Padding
			},
			TextStyleSpec { 1.75*cm }
		}
	);

	mTitleLabel->SetValue(mTitle);

	mTitleIsVisible = true;
}

void MinimalWindow::MakeTitleInvisible()
{
	mTitleLabel->SetValue("");

	mTitleLabel->SetSpecifiedStyle
	(
		StyleBlock
		{
			BoxingStyleSpec
			{
				BoxThicknessSpec::Unspecified,											// Margin
				LogicalBoxThickness { { 2*cm, 2*cm }, { 1*cm, 1*cm }, { 0*cm, 0*cm } },	// Padding
			},
			TextStyleSpec { tinyLen }
		}
	);

	mTitleIsVisible = false;
}
