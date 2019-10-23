#include "TextField.hpp"

#include <Unicorn/Utils/Math/Constants.hpp>

using namespace std;
using namespace boost::qvm;

using namespace Unicorn::Utils::Math;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::detail;
using namespace Unicorn::Xr::detail::Parts;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Sources;
using namespace Unicorn::Xr::Styling;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Features;

TextField::TextField() :
	TextField("Unnamed Text Field")
{
}

TextField::TextField(const utf8 &name) :
	TextField(name, "")
{
}

TextField::TextField(const utf8 &name, const utf8 &value) :
	TextField(name, static_pointer_cast<Source<utf8>>(make_shared<StorageSource<utf8>>(value)))
{
}

TextField::TextField(const utf8 &name, const shared_ptr<Source<utf8>> &source) :
	BasicTextFeature(name, source),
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

	GetOgreText()->SetColour(Ogre::ColourValue::Black);
	SetAlignment(Layout::Alignment::TextStartCenter);
}

void TextField::HandleEffectiveStyleChanged(const Style &oldStyle, const Style &newStyle)
{
	BasicTextFeature::HandleEffectiveStyleChanged(oldStyle, newStyle);
	UpdateBrackets();
}

void TextField::HandleThemeChanged()
{
	BasicTextFeature::HandleThemeChanged();
	UpdateBrackets();
	
	const auto theme = GetTheme();
	
	const auto bracketMaterial = theme->GetMaterial(Xr::detail::Material::Regular);
	mBracket00->SetMaterial(bracketMaterial);
	mBracket01->SetMaterial(bracketMaterial);
	mBracket10->SetMaterial(bracketMaterial);
	mBracket11->SetMaterial(bracketMaterial);
	
	mPaper->SetMaterial(theme->GetMaterial(Xr::detail::Material::Paper));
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
