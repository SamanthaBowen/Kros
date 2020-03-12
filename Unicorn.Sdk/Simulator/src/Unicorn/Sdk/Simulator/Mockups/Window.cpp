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
}

Window::Window() :
	Window("Unnamed Window", Grey, nullptr)
{
}

Window::Window(utf8 title, Color accentColor, unique_ptr<Widget> innerWidget) :
	LinearContainer(DirectionSpec::NextLine)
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
	
	{
		auto titleLabel = make_unique<Label>("Window Title Label", title);
		mTitleLabel = titleLabel.get();
		mTitleSection = make_unique<Section>("Window Title Section", unique_ptr<Widget>(move(titleLabel)));
	}

	mTitleLabel->SetSpecifiedStyle
	(
		StyleBlock
		{
			BoxingStyleSpec
			{
				BoxThicknessSpec::Unspecified,											// Margin
				LogicalBoxThickness { { 2*cm, 2*cm }, { 1*cm, 1*cm }, { 0*cm, 0*cm } },	// Padding
			}
		}
	);

	mTitleSection->SetSpecifiedStyle
	(
		StyleSpec
		{
			{ StyleTag::Accent },
			StyleBlock { TextStyleSpec { 4*cm } }
		}
	);

	AddWidgetUnowned(mTitleSection, 0, LinearContainer::AcrossSizeMode::Max);
	SetInnerWidget(move(innerWidget));
}

void Window::SetInnerWidget(unique_ptr<Widget> innerWidget)
{
	mInnerWidget = move(innerWidget);

	if (mInnerWidget)
	{
		// TODO: Have Window use internal Stylesheet instead of overwriting inner widget's Specified Style.
		mInnerWidget->SetSpecifiedStyle
		(
			StyleBlock
			{
				BoxingStyleSpec
				{
					BoxThicknessSpec::Unspecified,													// Margin
					LogicalBoxThickness { { 2*cm, 2*cm }, { 0*cm, 2*cm }, { (1/32.0)*cm, 0*cm } },	// Padding
				}
			}
		);

		AddWidgetUnowned(mInnerWidget, LinearContainer::AlongSizeMode::Max);
	}
}
