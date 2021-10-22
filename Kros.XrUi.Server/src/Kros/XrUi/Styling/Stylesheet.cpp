#include "Stylesheet.hpp"

#include <Kros/Aux/Graphics/Colors/IccProfile.hpp>
#include <Kros/Aux/Graphics/Colors/Rgb.hpp>

#include "Kros/XrUi/Root.hpp"
#include "Kros/XrUi/TextCaret.hpp"
#include "Kros/XrUi/TextSelectionSpan.hpp"
#include "Kros/XrUi/Input/detail/KeyButton.hpp"
#include "Kros/XrUi/Reference/Metric.hpp"

#include "Kros/XrUi/Widgets/Popup.hpp"
#include "Kros/XrUi/Widgets/PopupButton.hpp"
#include "Kros/XrUi/Widgets/Section.hpp"
#include "Kros/XrUi/Widgets/SliderBase.hpp"
#include "Kros/XrUi/Widgets/SliderHandle.hpp"
#include "Kros/XrUi/Widgets/SliderFilling.hpp"
#include "Kros/XrUi/Widgets/Widget.hpp"

#include "Kros/XrUi/Widgets/Containers/FreeformContainer.hpp"
#include "Kros/XrUi/Widgets/Containers/LinearContainer.hpp"
#include "Kros/XrUi/Widgets/Containers/Grid2dContainer.hpp"
#include "Kros/XrUi/Widgets/Containers/Grid3dContainer.hpp"
#include "Kros/XrUi/Widgets/Containers/BookContainer.hpp"
#include "Kros/XrUi/Widgets/Containers/ScrollableContainer.hpp"

#include "Kros/XrUi/Widgets/Features/CheckBoxButton.hpp"
#include "Kros/XrUi/Widgets/Features/TextField.hpp"
#include "Kros/XrUi/Widgets/Features/ToggleButton.hpp"

using namespace std;
using namespace Kros::Aux::Graphics::Colors;
using namespace Kros::Utils;
using namespace Kros::Utils::Geometry;

using namespace Kros::XrUi;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Reference;
using namespace Kros::XrUi::Styling;
using namespace Kros::XrUi::Styling::detail;
using namespace Kros::XrUi::Widgets;
using namespace Kros::XrUi::Widgets::Containers;
using namespace Kros::XrUi::Widgets::Features;

Stylesheet::Builder::Builder()
{
}

void Stylesheet::Builder::AddBlockImpl(StyleSelector selector, const StyleBlock &block)
{
	if (mBlocksBySelector.count(selector))
		mBlocksBySelector.at(selector) = block.GetCascaded(mBlocksBySelector.at(selector));
	else
		mBlocksBySelector.emplace(selector, block);
}

namespace
{
	constexpr auto DodgerBlue		= Rgb<uint8_t>(0x1E, 0x90, 0xFF);
	constexpr auto MediumSeaGreen	= Rgb<uint8_t>(0x3C, 0xB3, 0x71);
	constexpr auto Tomato			= Rgb<uint8_t>(0xFF, 0x63, 0x47);
	constexpr auto WebOrange		= Rgb<uint8_t>(0xFF, 0xA5, 0x00);
	constexpr auto WebViolet		= Rgb<uint8_t>(0xEE, 0x82, 0xEE);
	constexpr auto LightGray		= Rgb<uint8_t>(0xD3, 0xD3, 0xD3);
	constexpr auto White			= Rgb<uint8_t>(0xFF, 0xFF, 0xFF);
	constexpr auto WhiteSmoke		= Rgb<uint8_t>(0xF5, 0xF5, 0xF5);
	constexpr auto JetBlack			= Rgb<uint8_t>(0x34, 0x34, 0x34);
	
	template <typename T>
	Color FromSrgb(T relative)
	{
		return IccProfile::GetSrgbProfile()->GetConverterToColor<T>()(relative);
	}
	
	constexpr Color FromRgb(Rgb<float> relative)
	{
		return
			{
				relative.R,
				relative.G,
				relative.B
			};
	}
	
	constexpr Colora Multiply(Colora color, float multiplier)
	{
		return
			Colora
			{
				color.Red * multiplier,
				color.Green * multiplier,
				color.Blue * multiplier,
				color.Alpha * multiplier
			};
	}
	
	constexpr ColoraSpecReferenceComputation Multiply(ColoraSpecReferenceComputation color, float multiplier)
	{
		return
			ColoraSpecReferenceComputation(color, multiplier);
	}
	
	constexpr ColoraSpecReferenceComputation Multiply(ColoraSpecReferenceComputation color, float colorMultiplier, float alphaMultiplier)
	{
		return
			ColoraSpecReferenceComputation(color, colorMultiplier, alphaMultiplier);
	}
	
	constexpr ColoraSpecReferenceComputation Blend(ColoraSpecReferenceComputation color, Colora over)
	{
		return color.Blend(over);
	}
	
	constexpr auto HighlightColor =			Colora { 1, 1, 1, 0.25 };
	
	constexpr double TranslucentAlpha = 0.25;
	constexpr auto BackgroundTranslucentColorRef =	ColoraSpecReferenceComputation(ColoraSpecReference::Background, 1.0, TranslucentAlpha);
	constexpr auto AccentTranslucentColorRef =		ColoraSpecReferenceComputation(ColoraSpecReference::Accent, 1.0, TranslucentAlpha);
	
	constexpr auto BackgroundPhongMaterial =
		PhongMaterialSpec
		(
			Colora(0, 0, 0, 1),									// Emmissive Color
			Multiply(ColoraSpecReference::Background, 0.75),	// Ambient Color
			Multiply(ColoraSpecReference::Background, 0.25),	// Diffuse Color
			Colora(1, 1, 1, 1),									// Specular Color
			64.0												// Specular Shininess
		);
	
	constexpr auto ForegroundPhongMaterial =
		PhongMaterialSpec
		(
			Colora(0, 0, 0, 1),									// Emmissive Color
			Multiply(ColoraSpecReference::Foreground, 0.75),	// Ambient Color
			Multiply(ColoraSpecReference::Foreground, 0.25),	// Diffuse Color
			Colora(1, 1, 1, 1),									// Specular Color
			64.0												// Specular Shininess
		);
	
	constexpr auto HighlightedForegroundPhongMaterial =
		PhongMaterialSpec
		(
			Colora(0, 0, 0, 1).Blend(HighlightColor),			// Emmissive Color
			Multiply(ColoraSpecReference::Foreground, 0.75),	// Ambient Color
			Multiply(ColoraSpecReference::Foreground, 0.25),	// Diffuse Color
			Colora(1, 1, 1, 1),									// Specular Color
			64.0												// Specular Shininess
		);
	
	constexpr auto HighlightedBackgroundPhongMaterial =
		PhongMaterialSpec
		(
			Colora(0, 0, 0, 1).Blend(HighlightColor),			// Emmissive Color
			Multiply(ColoraSpecReference::Background, 0.75),	// Ambient Color
			Multiply(ColoraSpecReference::Background, 0.25),	// Diffuse Color
			Colora(1, 1, 1, 1),									// Specular Color
			64.0												// Specular Shininess
		);
	
	constexpr auto BackgroundTranslucentPhongMaterial =
		PhongMaterialSpec
		(
			Colora(0, 0, 0, TranslucentAlpha),				// Emmissive Color
			Multiply(BackgroundTranslucentColorRef, 0.75),	// Ambient Color
			Multiply(BackgroundTranslucentColorRef, 0.25),	// Diffuse Color
			Colora(1, 1, 1, 0.0),							// Specular Color
			64.0											// Specular Shininess
		);

	constexpr auto HighlightedBackgroundTranslucentPhongMaterial =
		PhongMaterialSpec
		(
			Colora(0, 0, 0, TranslucentAlpha).Blend(HighlightColor),	// Emmissive Color
			Multiply(BackgroundTranslucentColorRef, 0.75),	// Ambient Color
			Multiply(BackgroundTranslucentColorRef, 0.25),	// Diffuse Color
			Colora(1, 1, 1, 0.0),								// Specular Color
			64.0												// Specular Shininess
		);
	
	constexpr auto BackgroundSolidMaterial =
		SolidColorMaterialSpec(ColoraSpecReference::Background);
	
	constexpr auto AccentTranslucentSolidMaterial =
		SolidColorMaterialSpec(AccentTranslucentColorRef);
	
	constexpr auto AccentPhongMaterial =
		PhongMaterialSpec
		(
			Colora(0, 0, 0, TranslucentAlpha),				// Emmissive Color
			Multiply(ColoraSpecReference::Accent, 0.75),	// Ambient Color
			Multiply(ColoraSpecReference::Accent, 0.25),	// Diffuse Color
			Colora(1, 1, 1, 1),								// Specular Color
			64.0											// Specular Shininess
		);
	
	constexpr auto HighlightedAccentPhongMaterial =
		PhongMaterialSpec
		(
			Colora(0, 0, 0, TranslucentAlpha).Blend(HighlightColor),	// Emmissive Color
			Multiply(ColoraSpecReference::Accent, 0.75),				// Ambient Color
			Multiply(ColoraSpecReference::Accent, 0.25),				// Diffuse Color
			Colora(1, 1, 1, 1),											// Specular Color
			64.0														// Specular Shininess
		);
}

shared_ptr<Stylesheet> Stylesheet::CreateDefaultStylesheet()
{
	constexpr auto tinyLen = (1/32.0)*cm;

	return
		make_shared<Stylesheet>
		(
			Builder()
				.AddBlock
				(
					StyleSelector::GetUniversalSelector(),
					StyleBlock
					{
						ColorStyleSpec
						{
							ColoraSpec::Unspecified,	// Foreground Color
							ColoraSpec::Unspecified,	// Background Color
							ColoraSpec::Inherit,		// Accent Color
							ColoraSpec::Unspecified		// Text Color
						},
						ModelStyleSpec
						{
							ForegroundPhongMaterial,	// Foreground Material
							BackgroundPhongMaterial,	// Background Material
							AccentPhongMaterial			// Accent Material
						},
						FlowStyleSpec
						{
							Orientation::Horizontal,
							HorizontalFlow::LtrTtb,
							VerticalFlow::TtbLtr
						},
						LayoutStyleSpec
						{
							SizeSpec::Auto,						// Size
							//SizeSpec::Zero,					// Size Minimums
							//SizeSpec::Infinity				// Size Maximums
							Resizability(false, false, false),	// Resizability
							BoxThickness { { tinyLen, tinyLen }, { tinyLen, tinyLen }, { tinyLen, 0*cm } },	// Margin
							BoxThickness { 0*cm },															// Padding
							FramingSpec
							{
								FramingFacesSpec
								{
									// Thickness
									BoxFaces3d<LengthSpec>
									{
										0*cm, 0*cm,
										0*cm, 0*cm,
										1.5*cm, 0*cm
									},
									false			// Visibility
								}
							},
						},
						BoxingStyleSpec
						{
							BackgroundPhongMaterial,	// Frame Material
						},
						TextStyleSpec
						{
							LengthSpec::Unspecified		// Font Size	// TODO: Unspecified or Inherit?
						},
						ButtonStyleSpec
						{
							ButtonLengthSpec::MaxTravel,			// Travel
							0.75 * ButtonLengthSpec::SlotDepth,		// Max Travel
							0.75 * ButtonLengthSpec::SlotDepth,		// Block Depth
							1.0*cm,									// Slot Depth
							{ 0.125*cm, 0.125*cm },					// Slot Padding
							//BackgroundTranslucentPhongMaterial	// Slot Material
							HighlightedBackgroundPhongMaterial		// Slot Material
						}
					}
				)
				.AddBlock
				(
					StyleSelector::GetTypeSelector<Root>(),
					StyleBlock
					{
						ColorStyleSpec
						{
							Colora(FromRgb(WhiteSmoke)),	// Foreground Color
							Colora(FromRgb(LightGray)),		// Background Color
							Colora(FromRgb(DodgerBlue)),	// Accent Color
							Colora(FromRgb(JetBlack))		// Text Color
						},
						TextStyleSpec
						{
							1.75*cm	// Font Size
						},
					}
				)
				.AddBlock
				(
					StyleSelector::GetTypeSelector<Section>(),
					StyleBlock
					{
						ColorStyleSpec
						{
							Colora(FromRgb(WhiteSmoke)),	// Foreground Color
							Colora(FromRgb(LightGray)),		// Background Color
							ColoraSpec::Inherit,			// Accent Color
							Colora(FromRgb(JetBlack))		// Text Color
						},
						TextStyleSpec
						{
							1.75*cm	// Font Size
						},
					}
				)
				.AddBlock
				(
					StyleSelector::GetTypeSelector<Popup>(),
					StyleBlock
					{
						LayoutStyleSpec
						{
							BoxThicknessSpec::Unspecified,
							BoxThickness(0*cm),
							FramingFacesSpec { FramingFacesVisibilitySpec::BackOnly }
						},
					}
				)
				.AddBlock
				(
					StyleSelector::GetTypeSelector<ScrollableContainer>().GetAsDirectParentSelector(), // TODO: ScrollableContainer with User Scrolling should be considered "User Arrangeable".
					StyleBlock
					{
						LayoutStyleSpec
						{
							BoxThicknessSpec::Unspecified,												// Margin
							LogicalBoxThickness { { 0*cm, 0*cm }, { 0*cm, 0*cm }, { tinyLen, 2*cm } },	// Padding
						}
					}
				)
				// TODO: Selector |
				.AddBlock
				(
					StyleSelector::GetTypeSelector<FreeformContainer>().GetAsDirectParentSelector() & StylePseudoTag::UserArrangeable,
					StyleBlock
					{
						LayoutStyleSpec
						{
							BoxThicknessSpec::Unspecified,												// Margin
							LogicalBoxThickness { { 2*cm, 2*cm }, { 2*cm, 2*cm }, { tinyLen, 0*cm } },	// Padding
							FramingFacesSpec { FramingFacesVisibilitySpec::BackOnly }
						}
					}
				)
				.AddBlock
				(
					StyleSelector::GetTypeSelector<BookContainer>().GetAsDirectParentSelector() & StylePseudoTag::UserArrangeable,
					StyleBlock
					{
						LayoutStyleSpec
						{
							BoxThicknessSpec::Unspecified,												// Margin
							LogicalBoxThickness { { 2*cm, 2*cm }, { 2*cm, 2*cm }, { tinyLen, 0*cm } },	// Padding
							FramingFacesSpec { FramingFacesVisibilitySpec::BackOnly }
						},
					}
				)
				.AddBlock
				(
					StyleSelector::GetTypeSelector<LinearContainer>().GetAsDirectParentSelector()
						 & StylePseudoTag::UserArrangeable,
					StyleBlock
					{
						LayoutStyleSpec { FramingFacesSpec { FramingFacesVisibilitySpec::BackOnly } },
					}
				)
				.AddBlock
				(
					(
						StyleSelector::GetTypeSelector<LinearContainer>()
							& StylePseudoTag::DirectionHorizontal
					).GetAsDirectParentSelector(),
					StyleBlock { LayoutStyleSpec { PhysicalSizeSpec { SizeLengthSpec::Unspecified, SizeLengthContainerRatio(1) } } }
				)
				.AddBlock
				(
					(
						StyleSelector::GetTypeSelector<LinearContainer>()
							& StylePseudoTag::DirectionVertical
					).GetAsDirectParentSelector(),
					StyleBlock { LayoutStyleSpec { PhysicalSizeSpec { SizeLengthContainerRatio(1), SizeLengthSpec::Unspecified } } }
				)
				.AddBlock
				(
					(
						StyleSelector::GetTypeSelector<LinearContainer>()
							& StylePseudoTag::DirectionHorizontal
					).GetAsDirectParentSelector()
						& StylePseudoTag::UserArrangeable,
					StyleBlock
					{
						LayoutStyleSpec
						{
							BoxThicknessSpec::Unspecified,												// Margin

							// TODO: This is incorrect if flow is primarily vertical.
							LogicalBoxThickness { { 0*cm, 0*cm }, { 0*cm, 2*cm }, { tinyLen, 0*cm } },	// Padding
						},
					}
				)
				.AddBlock
				(
					(
						StyleSelector::GetTypeSelector<LinearContainer>()
							& StylePseudoTag::DirectionVertical
					).GetAsDirectParentSelector()
						& StylePseudoTag::UserArrangeable,
					StyleBlock
					{
						LayoutStyleSpec
						{
							BoxThicknessSpec::Unspecified,												// Margin

							// TODO: This is incorrect if flow is primarily vertical.
							LogicalBoxThickness { { 2*cm, 0*cm }, { 0*cm, 0*cm }, { tinyLen, 0*cm } },	// Padding
						},
					}
				)
				// TODO: Selector |
				.AddBlock
				(
					StyleSelector::GetTypeSelector<Grid2dContainer>().GetAsDirectParentSelector()
						& StylePseudoTag::UserArrangeable,
					StyleBlock
					{
						LayoutStyleSpec
						{
							BoxThicknessSpec::Unspecified,												// Margin
							LogicalBoxThickness { { 0*cm, 0*cm }, { 0*cm, 2*cm }, { tinyLen, 0*cm } },	// Padding
							FramingFacesSpec { FramingFacesVisibilitySpec::BackOnly }
						},
					}
				)
				.AddBlock
				(
					StyleSelector::GetTypeSelector<Grid3dContainer>().GetAsDirectParentSelector()
						& StylePseudoTag::UserArrangeable,
					StyleBlock
					{
						LayoutStyleSpec
						{
							BoxThicknessSpec::Unspecified,												// Margin
							LogicalBoxThickness { { 0*cm, 0*cm }, { 0*cm, 2*cm }, { tinyLen, 0*cm } },	// Padding
							FramingFacesSpec { FramingFacesVisibilitySpec::BackOnly }
						},
					}
				)
				.AddBlock
				(
					StyleSelector::GetTypeSelector<TextField>(),
					StyleBlock
					{
						ColorStyleSpec
						{
							ColoraSpec::Unspecified,	// Foreground
							Colora(1.0, 1.0, 1.0, 1.0),	// Background
							ColoraSpec::Unspecified,	// Accent
							Colora(0.0, 0.0, 0.0, 1.0),	// Text
						},
						ModelStyleSpec
						{
							MaterialSpec::Unspecified,	// Foreground Material
							BackgroundSolidMaterial		// Background Material
						}
					}
				)
				.AddBlock
				(
					StyleSelector::GetTypeSelector<TextCaret>(),
					ModelStyleSpec
					{
						AccentTranslucentSolidMaterial,	// Foreground Material
					}
				)
				.AddBlock
				(
					StyleSelector::GetTypeSelector<TextSelectionSpan>(),
					ModelStyleSpec
					{
						AccentTranslucentSolidMaterial,	// Foreground Material
					}
				)
				.AddBlock
				(
					StyleSelector::GetTypeSelector<ScrollableContainer>(),
					ModelStyleSpec
					{
						MaterialSpec::Unspecified,	// Foreground
						HighlightedBackgroundTranslucentPhongMaterial,	// Background
					}
				)
				.AddBlock
				(
					StyleSelector::GetTypeSelector<SliderBase>(),
					ModelStyleSpec
					{
						MaterialSpec::Unspecified,	// Foreground
						BackgroundPhongMaterial,	// Background
					}
				)
				.AddBlock
				(
					StyleSelector::GetTypeSelector<Input::detail::KeyButton>(),
					StyleBlock
					{
						ButtonStyleSpec
						{
							4*mm,	// Travel
							4*mm,	// Max Travel
							ButtonLengthSpec::Unspecified,		// Block Depth
							ButtonLengthSpec::Unspecified,		// Slot Depth
							ButtonSlotPaddingSpec::Unspecified,	// Slot Padding
							MaterialSpec::Unspecified			// Slot Material
						}
					}
				)
				.AddBlock
				(
					StyleSelector::GetTypeSelector<Input::detail::KeyButton>() & StylePseudoTag::Toggled,
					StyleBlock
					{
						ButtonStyleSpec
						{
							3*mm,								// Travel
							ButtonLengthSpec::Unspecified,		// Max Travel
							ButtonLengthSpec::Unspecified,		// Block Depth
							ButtonLengthSpec::Unspecified,		// Slot Depth
							ButtonSlotPaddingSpec::Unspecified,	// Slot Padding
							MaterialSpec::Unspecified			// Slot Material
						}
					}
				)
				.AddBlock
				(
					StylePseudoTag::Pressed,
					StyleBlock
					{
						ColorStyleSpec
						{
							Blend(ColoraSpec::Foreground, HighlightColor),	// Foreground Color
							Blend(ColoraSpec::Background, HighlightColor),	// Background Color
							Blend(ColoraSpec::Accent, HighlightColor)		// Accent Color
						},
						ModelStyleSpec
						{
							HighlightedForegroundPhongMaterial,				// Foreground Material
							HighlightedBackgroundPhongMaterial,				// Background Material
							HighlightedAccentPhongMaterial					// Accent Material
						}
					}
				)
				.AddBlock
				(
					StylePseudoTag::Toggled,
					StyleBlock
					{
						ColorStyleSpec
						{
							Blend(ColoraSpec::Foreground, HighlightColor),	// Foreground Color
							Blend(ColoraSpec::Background, HighlightColor),	// Background Color
							Blend(ColoraSpec::Accent, HighlightColor)		// Accent Color
						},
						ModelStyleSpec
						{
							HighlightedForegroundPhongMaterial,	// Foreground Material
							HighlightedBackgroundPhongMaterial,	// Background Material
							HighlightedAccentPhongMaterial		// Accent Material
						},
						ButtonStyleSpec
						{
							0.5 * ButtonLengthSpec::MaxTravel,	// Travel
							ButtonLengthSpec::Unspecified,		// Max Travel
							ButtonLengthSpec::Unspecified,		// Block Depth
							ButtonLengthSpec::Unspecified,		// Slot Depth
							ButtonSlotPaddingSpec::Unspecified,	// Slot Padding
							MaterialSpec::Unspecified			// Slot Material
						}
					}
				)
				.AddBlock
				(
					StyleSelector::GetTypeSelector<ToggleButton>() & StylePseudoTag::Untoggled,
					StyleBlock
					{
						ColorStyleSpec
						{
							ColoraSpec::Foreground,		// Foreground Color
							ColoraSpec::Background,		// Background Color
							ColoraSpec::Accent			// Accent Color
						},
						ModelStyleSpec
						{
							ForegroundPhongMaterial,	// Foreground Material
							BackgroundPhongMaterial,	// Background Material
							AccentPhongMaterial			// Accent Material
						}
					}
				)
				.AddBlock
				(
					StyleSelector::GetTypeSelector<CheckBoxButton>() & StylePseudoTag::Untoggled,
					StyleBlock
					{
						ColorStyleSpec
						{
							ColoraSpec::Foreground,		// Foreground Color
							ColoraSpec::Background,		// Background Color
							ColoraSpec::Accent			// Accent Color
						},
						ModelStyleSpec
						{
							ForegroundPhongMaterial,	// Foreground Material
							BackgroundPhongMaterial,	// Background Material
							AccentPhongMaterial			// Accent Material
						}
					}
				)
				.AddBlock
				(
					StyleSelector::GetTypeSelector<SliderHandle>() & StylePseudoTag::Grabbed,
					StyleBlock
					{
						ColorStyleSpec
						{
							ColoraSpec::Unspecified,						// Foreground Color
							Blend(ColoraSpec::Background, HighlightColor),	// Background Color
							Blend(ColoraSpec::Accent, HighlightColor)		// Accent Color
						},
						ModelStyleSpec
						{
							HighlightedForegroundPhongMaterial,	// Foreground Material
							HighlightedBackgroundPhongMaterial,	// Background Material
							HighlightedAccentPhongMaterial		// Accent Material
						}
					}
				)
				.AddBlock
				(
					StyleSelector::GetTypeSelector<SliderFilling>() & StylePseudoTag::Grabbed,
					StyleBlock
					{
						ColorStyleSpec
						{
							ColoraSpec::Unspecified,						// Foreground Color
							Blend(ColoraSpec::Background, HighlightColor),	// Background Color
							Blend(ColoraSpec::Accent, HighlightColor)		// Accent Color
						},
						ModelStyleSpec
						{
							HighlightedForegroundPhongMaterial,	// Foreground Material
							HighlightedBackgroundPhongMaterial,	// Background Material
							HighlightedAccentPhongMaterial		// Accent Material
						}
					}
				)
				/*
				.AddBlock
				(
					StyleSelector::GetTypeSelector<PopupButton>(),
					StyleBlock
					{
						ButtonStyleSpec
						{
							0.75*cm,							// Travel
							1.25*cm,							// Max Travel
							1*cm,								// Block Depth
							1.50*cm,							// Slot Depth
							ButtonSlotPaddingSpec::Unspecified,	// Slot Padding
							MaterialSpec::Unspecified			// Slot Material
						}
					}
				)
				.AddBlock
				(
					StyleSelector::GetTypeSelector<PopupButton>() & StylePseudoTag::Toggled,
					StyleBlock
					{
						ButtonStyleSpec
						{
							1.25*cm,							// Travel
							ButtonLengthSpec::Unspecified,		// Max Travel
							ButtonLengthSpec::Unspecified,		// Block Depth
							ButtonLengthSpec::Unspecified,		// Slot Depth
							ButtonSlotPaddingSpec::Unspecified,	// Slot Padding
							MaterialSpec::Unspecified			// Slot Material
						}
					}
				)
				*/
				.AddBlock
				(
					StyleTag::Accent,
					StyleBlock
					{
						ColorStyleSpec
						{
							ColoraSpecReference::Accent,	// Foreground Color
							ColoraSpecReference::Accent,	// Background Color
							ColoraSpec::Unspecified,		// Accent Material
							Colora(FromRgb(White))			// Text Color
						}
					}
				)
				.AddBlock
				(
					StylePseudoTag::BeingDragged,
					StyleBlock
					{
						BoxingStyleSpec
						{
							HighlightedBackgroundPhongMaterial,	// Frame Material
						},
					}
				)
		);
}

Stylesheet::Stylesheet(Builder &&builder) :
	mBlocksBySelector(move(builder.mBlocksBySelector))
{
	for (const auto &blockBySelector : mBlocksBySelector)
		blockBySelector.first.SetKeyMask(mKeyMask);
}

bool Stylesheet::GetIsFullySpecified() const
{
	return GetUniversalBlock().GetIsFullySpecified();
}

StyleBlock Stylesheet::GetUniversalBlock() const
{
	return GetCascadedBlock(nullptr);
}

StyleBlock Stylesheet::GetRootCascadedBlock() const
{
	return mBlocksBySelector.at(StyleSelector::GetTypeSelector<Root>()).GetCascaded(GetUniversalBlock());
}

StyleBlock Stylesheet::GetCascadedBlock(const StylableEntity *entity) const
{
	if (entity)
	{
		const auto iter = mBlocksByKeyCascaded.find(entity->mStyleKeyMasked);

		if (iter != mBlocksByKeyCascaded.end())
			return iter->second;
		else
			return GenerateCascadedBlock(entity);
	}
	else
	{
		if (mUniversalBlockCached)
			return *mUniversalBlockCached;
		else
			return GenerateCascadedBlock(nullptr);
	}
}

StyleBlock Stylesheet::GenerateCascadedBlock(const StylableEntity *entity) const
{
	StyleBlock cascadedBlock;
	
	for (const auto &blockBySelector : mBlocksBySelector)
	{
		if (blockBySelector.first.Selects(entity))
			cascadedBlock = blockBySelector.second.GetCascaded(cascadedBlock);
	}
	
	if (entity)
		mBlocksByKeyCascaded.emplace(entity->mStyleKeyMasked, cascadedBlock);
	else
		mUniversalBlockCached = cascadedBlock;

	return cascadedBlock;
}
