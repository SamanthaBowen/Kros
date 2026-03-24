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

#include "TextField.hpp"

#include <Kros/Utils/Math/Constants.hpp>

#include "Kros/XrUi/detail/Theme.hpp"

using namespace std;
using namespace boost::qvm;

using namespace Kros::Utils::Math;
using namespace Kros::Utils::Text;

using namespace Kros::XrUi;
using namespace Kros::XrUi::detail;
using namespace Kros::XrUi::detail::Parts;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Sources;
using namespace Kros::XrUi::Styling;
using namespace Kros::XrUi::Widgets;
using namespace Kros::XrUi::Widgets::Features;

TextField::TextField() :
	TextField("Unnamed Text Field")
{
}

TextField::TextField(utf8 name) :
	TextField(move(name), "")
{
}

TextField::TextField(utf8 name, utf8 value) :
	TextField(move(name), static_pointer_cast<Source<utf8>>(make_shared<StorageSource<utf8>>(move(value))))
{
}

TextField::TextField(utf8 name, shared_ptr<Source<utf8>> source) :
	TextField(move(name), move(source), true)
{
}

TextField::TextField(utf8 name, shared_ptr<Source<utf8>> source, bool isMultiline) :
	BasicTextFeature(move(name), move(source), isMultiline),
	mBracket00(AddChildUnowned(make_unique<Bracket>())),
	mBracket01(AddChildUnowned(make_unique<Bracket>())),
	mBracket10(AddChildUnowned(make_unique<Bracket>())),
	mBracket11(AddChildUnowned(make_unique<Bracket>())),
	mPaper(AddChildUnowned(make_unique<InsideOutCube>()))
{
	mBracket01->SetOrientation(rotz_quat(1*quarter_tau));
	mBracket11->SetOrientation(rotz_quat(2*quarter_tau));
	mBracket10->SetOrientation(rotz_quat(3*quarter_tau));
	
	SetSuggestsCaret(true);

	SetAlignment(Layout::Alignment::TextStartCenter);
}

void TextField::HandleEffectiveStyleChanged(const Style &oldStyle, const Style &newStyle)
{
	BasicTextFeature::HandleEffectiveStyleChanged(oldStyle, newStyle);
	UpdateBrackets();
	
	mPaper->SetMaterial(newStyle.Model.BackgroundMaterial);

	const auto bracketMaterial = newStyle.Model.Material;
	mBracket00->SetMaterial(bracketMaterial);
	mBracket01->SetMaterial(bracketMaterial);
	mBracket10->SetMaterial(bracketMaterial);
	mBracket11->SetMaterial(bracketMaterial);
}

void TextField::HandleThemeChanged()
{
	BasicTextFeature::HandleThemeChanged();
	UpdateBrackets();
}

void TextField::HandleSizeChanged(const Geometry::Size &oldSize, const Geometry::Size &newSize)
{
	BasicTextFeature::HandleSizeChanged(oldSize, newSize);
	mPaper->SetSize(newSize);
	
	UpdateBrackets();
}

void TextField::HandleEffectiveTextFlowChanged(const Flow &oldTextFlow, const Flow &newTextFlow)
{
	UpdateBrackets();
}

void TextField::UpdateBrackets()
{
	const auto &textStyle = GetEffectiveStyle().Texts;
	
	constexpr auto zeroLength = Length::from_value(0);
	
	const auto theme = GetTheme();
	
	const auto width = 0.25 * textStyle.FontSize;
	const auto thickness = width/3;
	const auto depth = theme->GetCaretDepth()/3;
	
	mBracket00->SetWidth(width);
	mBracket00->SetHeight(width);
	mBracket01->SetWidth(width);
	mBracket01->SetHeight(width);
	mBracket10->SetWidth(width);
	mBracket10->SetHeight(width);
	mBracket11->SetWidth(width);
	mBracket11->SetHeight(width);
	
	mBracket00->SetThickness(thickness);
	mBracket00->SetDepth(depth);
	mBracket01->SetThickness(thickness);
	mBracket01->SetDepth(depth);
	mBracket10->SetThickness(thickness);
	mBracket10->SetDepth(depth);
	mBracket11->SetThickness(thickness);
	mBracket11->SetDepth(depth);
	
	const auto sizeHalf = GetSize()/2;
	const auto widthHalf = width/2;
	mBracket00->SetPosition(-X(sizeHalf) + widthHalf, -Y(sizeHalf) + widthHalf, zeroLength);
	mBracket01->SetPosition(X(sizeHalf) - widthHalf, -Y(sizeHalf) + widthHalf, zeroLength);
	mBracket10->SetPosition(-X(sizeHalf) + widthHalf, Y(sizeHalf) - widthHalf, zeroLength);
	mBracket11->SetPosition(X(sizeHalf) - widthHalf, Y(sizeHalf) - widthHalf, zeroLength);
}
