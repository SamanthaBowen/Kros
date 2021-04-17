#include "Window.hpp"

#include <Kros/XrUi/Reference/Metric.hpp>

#include "Kros/Sdk/Simulator/Reference/Colors.hpp"

using namespace std;
using namespace Kros::Utils::Geometry;
using namespace Kros::Utils::Text;
using namespace Kros::Aux::Graphics::Colors;

using namespace Kros::XrUi;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Reference;
using namespace Kros::XrUi::Styling;
using namespace Kros::XrUi::Widgets;

using namespace Kros::Sdk::Simulator::Mockups;
using namespace Kros::Sdk::Simulator::Reference;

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
						LayoutStyleSpec
						{
							BoxThicknessSpec::Unspecified,	// Margin
							BoxThickness(0*cm),				// Padding
							FramingSpec
							{
								FramingFacesSpec { FramingFacesVisibilitySpec::BackOnly }
							}
						}
					}
				)
				.AddBlock
				(
					StyleSelector::GetTypeSelector<Window>().GetAsDirectParentSelector(),
					StyleBlock
					{
						LayoutStyleSpec
						{
							PhysicalSizeSpec { SizeLengthContainerRatio(1), SizeLengthContainerRatio(1) },	// Size
							BoxThicknessSpec::Unspecified,													// Margin
							LogicalBoxThickness { { 2*cm, 2*cm }, { 0*cm, 2*cm }, { (1/32.0)*cm, 0*cm } },	// Padding
						}
					}
				)
		);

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
				LayoutStyleSpec
				{
					LogicalSizeSpec { SizeLengthContainerRatio(1), SizeLengthSpec::Auto },			// Size
					BoxThickness { { tinyLen, tinyLen }, { tinyLen, tinyLen }, { tinyLen, 0*cm } },	// Margin
					BoxThickness { 0*cm }															// Padding
				},
			}
		}
	);

	AddWidgetUnowned(mTitleSection, 0);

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
		AddWidget(innerWidget);
}

void Window::SetInnerWidget(unique_ptr<Widget> innerWidget)
{
	if (mInnerWidget)
		RemoveWidget(mInnerWidget);

	mInnerWidget = innerWidget.get();

	if (innerWidget)
		AddWidget(move(innerWidget));
}
