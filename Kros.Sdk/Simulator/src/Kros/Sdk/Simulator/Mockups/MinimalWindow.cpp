/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#include "MinimalWindow.hpp"

#include <Kros/XrUi/Reference/Colors.hpp>
#include <Kros/XrUi/Reference/MeasurementUnits.hpp>

using namespace std;
using namespace Kros::Utils::Text;
using namespace Kros::Aux::Graphics::Colors;

using namespace Kros::XrUi::Reference;
using namespace Kros::XrUi::Styling;
using namespace Kros::XrUi::Widgets::Features;

using namespace Kros::Sdk::Simulator::Mockups;

namespace
{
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
	mTitleLabel->SetSpecifiedStyle({ StyleTag::Header1 });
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

bool MinimalWindow::GetTitleIsVisible()
{
	return mTitleIsVisible;
}

void MinimalWindow::SetTitleIsVisible(bool titleIsVisible)
{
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
			LayoutStyleSpec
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
	// HACK: Rather than removing or collapsing the label, we blank the text and shrink it so that the title Section will not be of zero size.

	mTitleLabel->SetValue("");

	mTitleLabel->SetSpecifiedStyle
	(
		StyleBlock
		{
			LayoutStyleSpec
			{
				BoxThicknessSpec::Unspecified,											// Margin
				LogicalBoxThickness { { 2*cm, 2*cm }, { 1*cm, 1*cm }, { 0*cm, 0*cm } },	// Padding
			},
			TextStyleSpec { tinyLen }
		}
	);

	mTitleIsVisible = false;
}
