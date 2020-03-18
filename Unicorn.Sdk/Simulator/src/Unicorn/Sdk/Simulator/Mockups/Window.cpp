#include "Window.hpp"

#include <Unicorn/Aux/Graphics/Colors/Rgb.hpp>
#include <Unicorn/Xr/Reference/Metric.hpp>

using namespace std;
using namespace Unicorn::Utils::Text;
using namespace Unicorn::Aux::Graphics::Colors;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Reference;
using namespace Unicorn::Xr::Styling;
using namespace Unicorn::Xr::Widgets;

using namespace Unicorn::Sdk::Simulator::Mockups;

namespace
{
	const shared_ptr<Stylesheet> gWindowStylesheet =
		make_shared<Stylesheet>
		(
			Stylesheet::Builder()
				.AddBlock
				(
					StyleSelector::GetTypeSelector<Window>(),
					StyleBlock
					{
						BoxingStyleSpec
						{
							BoxThicknessSpec::Unspecified,
							Styling::BoxThickness(0*cm),
							MaterialSpec::Unspecified,
							true
						}
					}
				)
				.AddBlock
				(
					StyleSelector::GetTypeSelector<Window>().GetAsDirectParentSelector(),
					StyleBlock
					{
						BoxingStyleSpec
						{
							BoxThicknessSpec::Unspecified,													// Margin
							LogicalBoxThickness { { 2*cm, 2*cm }, { 0*cm, 2*cm }, { (1/32.0)*cm, 0*cm } },	// Padding
						}
					}
				)
		);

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

Window::Window() :
	Window("Unnamed Window", Grey, nullptr)
{
}

Window::Window(utf8 name, Color accentColor, unique_ptr<Widget> innerWidget) :
	LinearContainer(move(name), DirectionSpec::NextLine),
	mInnerWidget(nullptr)
{
	SetSpecifiedStylesheet(gWindowStylesheet);
	SetAccentColor(accentColor);

	mTitleSection = make_unique<Section>("Window Title Section");

	mTitleSection->SetSpecifiedStyle
	(
		StyleSpec
		{
			{ StyleTag::Accent },
			StyleBlock
			{
				BoxingStyleSpec
				{
					BoxThickness { { tinyLen, tinyLen }, { tinyLen, tinyLen }, { tinyLen, 0*cm } },	// Margin
					BoxThickness { 0*cm }															// Padding
				},
			}
		}
	);

	AddWidgetUnowned(mTitleSection, 0, LinearContainer::AlongSizeMode::Preferred, LinearContainer::AcrossSizeMode::Max);
	SetInnerWidget(move(innerWidget));
}

Section *Window::GetTitleSection()
{
	return mTitleSection.get();
}

void Window::SetAccentColor(Color accentColor)
{
	SetSpecifiedStyle
	(
		StyleBlock
		{
			ColorStyleSpec
			{
				ColoraSpec::Unspecified,	// Foreground
				ColoraSpec::Unspecified,	// Background
				Colora(accentColor)			// Accent
			},
			BoxingStyleSpec
			{
				BoxThicknessSpec::Unspecified,
				Styling::BoxThickness(0*cm),
				MaterialSpec::Unspecified,
				true
			}
		}
	);
}

void Window::SetInnerWidget(Widget *innerWidget)
{
	if (mInnerWidget)
		RemoveWidget(mInnerWidget);

	mInnerWidget = innerWidget;

	if (innerWidget)
		AddWidget(innerWidget, LinearContainer::AlongSizeMode::Max);
}

void Window::SetInnerWidget(unique_ptr<Widget> innerWidget)
{
	if (mInnerWidget)
		RemoveWidget(mInnerWidget);

	mInnerWidget = innerWidget.get();

	if (innerWidget)
		AddWidget(move(innerWidget), LinearContainer::AlongSizeMode::Max);
}
