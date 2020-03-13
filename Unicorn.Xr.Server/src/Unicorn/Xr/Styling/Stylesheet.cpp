#include "Stylesheet.hpp"

#include <Unicorn/Aux/Graphics/Colors/IccProfile.hpp>
#include <Unicorn/Aux/Graphics/Colors/Rgb.hpp>

#include "Unicorn/Xr/Root.hpp"
#include "Unicorn/Xr/Reference/Metric.hpp"
#include "Unicorn/Xr/Widgets/Widget.hpp"
#include "Unicorn/Xr/Widgets/SliderHandle.hpp"
#include "Unicorn/Xr/Widgets/SliderFilling.hpp"
#include "Unicorn/Xr/Widgets/TextCaret.hpp"
#include "Unicorn/Xr/Widgets/TextSelectionSpan.hpp"
#include "Unicorn/Xr/Widgets/Containers/FreeformContainer.hpp"
#include "Unicorn/Xr/Widgets/Containers/LinearContainer.hpp"
#include "Unicorn/Xr/Widgets/Containers/Grid2dContainer.hpp"
#include "Unicorn/Xr/Widgets/Containers/Grid3dContainer.hpp"
#include "Unicorn/Xr/Widgets/Containers/BookContainer.hpp"
#include "Unicorn/Xr/Widgets/Containers/ScrollableContainer.hpp"
#include "Unicorn/Xr/Widgets/Features/Label.hpp"
#include "Unicorn/Xr/Widgets/Features/TextField.hpp"
#include "Unicorn/Xr/Widgets/Features/ToggleButton.hpp"

using namespace std;
using namespace Unicorn::Aux::Graphics::Colors;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Reference;
using namespace Unicorn::Xr::Styling;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Xr::Widgets::Features;

unordered_map<type_index, bool (*)(const StylableEntity *)> StyleSelector::sIsFunctions;

StyleSelector::StyleSelector(StyleTag tag) :
	mTags({ tag })
{
}

StyleSelector::StyleSelector(StylePseudoTag tag) :
	mPseudoTags({ tag })
{
}

StyleSelector::StyleSelector(type_index type) :
	mTypes({ type })
{
}

namespace
{
	template <typename T>
	unordered_set<T> Merge(const unordered_set<T> &lhs, const unordered_set<T> &rhs)
	{
		unordered_set<T> result = lhs;
		
		result.insert(rhs.begin(), rhs.end());
		return result;
	}
	
	template <typename T>
	unordered_set<T> Merge(unordered_set<T> &&lhs, unordered_set<T> &&rhs)
	{
		unordered_set<T> result = move(lhs);
		
		result.insert(rhs.begin(), rhs.end());
		rhs.clear();
		
		return result;
	}
}

StyleSelector StyleSelector::operator &(const StyleSelector &rhs) const&
{
	StyleSelector result;
	
	result.mTags = Merge(mTags, rhs.mTags);
	result.mPseudoTags = Merge(mPseudoTags, rhs.mPseudoTags);
	result.mTypes = Merge(mTypes, rhs.mTypes);
	
	result.mDirectParentSelector = mDirectParentSelector ? (rhs.mDirectParentSelector ? (*mDirectParentSelector & *rhs.mDirectParentSelector) : mDirectParentSelector) : rhs.mDirectParentSelector;
	result.mIndirectParentSelector = mIndirectParentSelector ? (rhs.mIndirectParentSelector ? (*mIndirectParentSelector & *rhs.mIndirectParentSelector) : mIndirectParentSelector) : rhs.mIndirectParentSelector;
	
	return result;
}

StyleSelector StyleSelector::operator &(StyleSelector &&rhs) &&
{
	StyleSelector result;
	
	result.mTags = Merge(move(mTags), move(rhs.mTags));
	result.mPseudoTags = Merge(move(mPseudoTags), move(rhs.mPseudoTags));
	result.mTypes = Merge(move(mTypes), move(rhs.mTypes));
	
	if (mDirectParentSelector and rhs.mDirectParentSelector)
	{
		result.mDirectParentSelector = *move(mDirectParentSelector) & *move(rhs.mDirectParentSelector);
		mDirectParentSelector = nullptr;
		rhs.mDirectParentSelector = nullptr;
	}
	else if (mDirectParentSelector)
		result.mDirectParentSelector = move(mDirectParentSelector);
	else if (rhs.mDirectParentSelector)
		result.mDirectParentSelector = move(rhs.mDirectParentSelector);
	
	if (mIndirectParentSelector and rhs.mIndirectParentSelector)
	{
		result.mIndirectParentSelector = *move(mIndirectParentSelector) & *move(rhs.mIndirectParentSelector);
		mIndirectParentSelector = nullptr;
		rhs.mIndirectParentSelector = nullptr;
	}
	else if (mIndirectParentSelector)
		result.mIndirectParentSelector = move(mIndirectParentSelector);
	else if (rhs.mIndirectParentSelector)
		result.mIndirectParentSelector = move(rhs.mIndirectParentSelector);
	
	return result;
}

bool StyleSelector::Selects(const StylableEntity *entity) const
{
	if (entity)
	{
		for (const auto tag : mTags)
		{
			if (!entity->GetHasStyleTag(tag))
				return false;
		}
	}
	else if (!mTags.empty())
		return false;
	
	if (const auto widget = dynamic_cast<const Widget *>(entity))
	{
		for (const auto tag : mPseudoTags)
		{
			if (!widget->GetHasStylePseudoTag(tag))
				return false;
		}
	}
	else if (!mPseudoTags.empty())
		return false;
	
	for (const auto type : mTypes)
	{
		if (!sIsFunctions.at(type)(entity))
			return false;
	}
	
	if (mDirectParentSelector)
	{
		if (!entity)
			return false;
		
		if (const auto parent = dynamic_cast<const StylableEntity *>(entity->GetParent()))
		{
			if (!mDirectParentSelector->Selects(parent))
				return false;
		}
		else
			return false;
	}
	
	if (mIndirectParentSelector)
	{
		if (!entity)
			return false;
		
		bool foundSelectedIndirectParent = false;
		
		for (auto indirectParent = entity->GetParent(); indirectParent != nullptr; indirectParent = indirectParent->GetParent())
		{
			if (const auto indirectParentStylable = dynamic_cast<const StylableEntity *>(indirectParent))
			{
				if (mIndirectParentSelector->Selects(indirectParentStylable))
				{
					foundSelectedIndirectParent = true;
					break;
				}
			}
		}
		
		if (!foundSelectedIndirectParent)
			return false;
	}
	
	return true;
}

string StyleSelector::to_string() const
{
	if (*this == GetUniversalSelector())
		return "*";
	
	stringstream builder;
	
	// TODO: This will be wrong if there is both an IndirectParentSelector and a DirectParentSelector
	
	if (mIndirectParentSelector)
		builder << mIndirectParentSelector->to_string() << " ";
	
	if (mDirectParentSelector)
		builder << mDirectParentSelector->to_string() << " > ";
	
	if (mTypes.size() > 1)
	{
		builder << "(";
		
		bool firstType = true;
		
		for (const auto &type : mTypes)
		{
			if (firstType)
				firstType = false;
			else
				builder << ", ";
			
			builder << type.name(); // TODO: ABI parse
		}
		
		builder << ")";
	}
	else if (mTypes.size() == 1)
		builder << mTypes.begin()->name(); // TODO: ABI parse
	
	for (const auto &tag : mTags)
		builder << "." << Styling::to_string(tag);
	
	for (const auto &tag : mPseudoTags)
		builder << ":" << Styling::to_string(tag);
	
	return builder.str();
}

Stylesheet::Builder::Builder()
{
}

void Stylesheet::Builder::AddBlockImpl(StyleSelector selector, const StyleBlock &block)
{
	if (mBlocksBySelector.count(selector))
		mBlocksBySelector.at(selector) = block.Cascade(mBlocksBySelector.at(selector));
	else
		mBlocksBySelector.emplace(selector, block);
}

namespace
{
	constexpr auto DogerBlue		= Rgb<uint8_t>(0x1E, 0x90, 0xFF);
	constexpr auto MediumSeaGreen	= Rgb<uint8_t>(0x3C, 0xB3, 0x71);
	constexpr auto Tomato			= Rgb<uint8_t>(0xFF, 0x63, 0x47);
	constexpr auto WebOrange		= Rgb<uint8_t>(0xFF, 0xA5, 0x00);
	constexpr auto WebViolet		= Rgb<uint8_t>(0xEE, 0x82, 0xEE);
	constexpr auto LightGray		= Rgb<uint8_t>(0xD3, 0xD3, 0xD3);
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
	constexpr auto BackgroundColor =		Colora { FromRgb(LightGray),	1.0 };
	
	constexpr auto FramePhongMaterial =
		PhongMaterialSpec
		(
			Colora(0, 0, 0, 1),					// Emmissive Color
			Multiply(BackgroundColor, 0.75),	// Ambient Color
			Multiply(BackgroundColor, 0.25),	// Diffuse Color
			Colora(1, 1, 1, 1),					// Specular Color
			64.0								// Specular Shininess
		);
	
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
							ColoraSpec::Unspecified		// Accent Color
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
						BoxingStyleSpec
						{
							BoxThickness { { tinyLen, tinyLen }, { tinyLen, tinyLen }, { tinyLen, 0*cm } },	// Margin
							BoxThickness { 0*cm },															// Padding
							MaterialSpec::Background,														// Frame Material
							false																			// Frame Is Visible
						},
						TextStyleSpec
						{
							FontSizeSpec::Unspecified	// Font Size	// TODO: Unspecified or Inherit?
						},
						ButtonStyleSpec
						{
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
							BackgroundColor,				// Background Color
							Colora(FromRgb(DogerBlue))		// Accent Color
						},
						TextStyleSpec
						{
							1.75*cm	// Font Size
						},
					}
				)
				.AddBlock
				(
					StyleSelector::GetTypeSelector<FreeformContainer>().GetAsDirectParentSelector() & StylePseudoTag::UserArrangeable,
					StyleBlock
					{
						BoxingStyleSpec
						{
							BoxThicknessSpec::Unspecified,												// Margin
							LogicalBoxThickness { { 2*cm, 2*cm }, { 2*cm, 2*cm }, { tinyLen, 0*cm } },	// Padding
							MaterialSpec::Unspecified,													// Frame Material
							true																		// Frame Is Visible
						}
					}
				)
				.AddBlock
				(
					StyleSelector::GetTypeSelector<ScrollableContainer>().GetAsDirectParentSelector(), // TODO: ScrollableContainer with User Scrolling should be considered "User Arrangeable".
					StyleBlock
					{
						BoxingStyleSpec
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
						BoxingStyleSpec
						{
							BoxThicknessSpec::Unspecified,												// Margin
							LogicalBoxThickness { { 2*cm, 2*cm }, { 2*cm, 2*cm }, { tinyLen, 0*cm } },	// Padding
							MaterialSpec::Unspecified,													// Frame Material
							true																		// Frame Is Visible
						}
					}
				)
				.AddBlock
				(
					StyleSelector::GetTypeSelector<BookContainer>().GetAsDirectParentSelector() &
					StylePseudoTag::UserArrangeable,
					StyleBlock
					{
						BoxingStyleSpec
						{
							BoxThicknessSpec::Unspecified,												// Margin
							LogicalBoxThickness { { 2*cm, 2*cm }, { 2*cm, 2*cm }, { tinyLen, 0*cm } },	// Padding
							MaterialSpec::Unspecified,													// Frame Material
							true																		// Frame Is Visible
						}
					}
				)
				.AddBlock
				(
					(StyleSelector::GetTypeSelector<LinearContainer>() & StylePseudoTag::DirectionVertical).GetAsDirectParentSelector() & StylePseudoTag::UserArrangeable,
					StyleBlock
					{
						BoxingStyleSpec
						{
							BoxThicknessSpec::Unspecified,												// Margin
							LogicalBoxThickness { { 0*cm, 0*cm }, { 0*cm, 2*cm }, { tinyLen, 0*cm } },	// Padding
							MaterialSpec::Unspecified,													// Frame Material
							true																		// Frame Is Visible
						}
					}
				)
				// TODO: Selector |
				.AddBlock
				(
					StyleSelector::GetTypeSelector<Grid2dContainer>().GetAsDirectParentSelector() & StylePseudoTag::UserArrangeable,
					StyleBlock
					{
						BoxingStyleSpec
						{
							BoxThicknessSpec::Unspecified,												// Margin
							LogicalBoxThickness { { 0*cm, 0*cm }, { 0*cm, 2*cm }, { tinyLen, 0*cm } },	// Padding
							MaterialSpec::Unspecified,													// Frame Material
							true																		// Frame Is Visible
						}
					}
				)
				.AddBlock
				(
					StyleSelector::GetTypeSelector<Grid3dContainer>().GetAsDirectParentSelector() & StylePseudoTag::UserArrangeable,
					StyleBlock
					{
						BoxingStyleSpec
						{
							BoxThicknessSpec::Unspecified,												// Margin
							LogicalBoxThickness { { 0*cm, 0*cm }, { 0*cm, 2*cm }, { tinyLen, 0*cm } },	// Padding
							MaterialSpec::Unspecified,													// Frame Material
							true																		// Frame Is Visible
						}
					}
				)
				.AddBlock
				(
					StyleSelector::GetTypeSelector<Label>(),
					StyleBlock
					{
						ColorStyleSpec
						{
							Colora(FromRgb(JetBlack)),	// Foreground
						}
					}
				)
				.AddBlock
				(
					StyleSelector::GetTypeSelector<TextField>(),
					StyleBlock
					{
						ColorStyleSpec
						{
							Colora(0.0, 0.0, 0.0, 1.0),	// Foreground
							Colora(1.0, 1.0, 1.0, 1.0)	// Background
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
				// TODO: operator |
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
				.AddBlock
				(
					StyleTag::Accent,
					StyleBlock
					{
						ColorStyleSpec
						{
							ColoraSpecReference::Accent,	// Foreground Color
							ColoraSpecReference::Accent		// Background Color
						}
					}
				)
				// TODO: operator |
				.AddBlock
				(
					StyleTag::Accent & StyleSelector::GetTypeSelector<Label>(),
					StyleBlock
					{
						ColorStyleSpec
						{
							Colora(1.0, 1.0, 1.0, 1.0),	// Foreground Color
						}
					}
				)
				.AddBlock
				(
					StyleSelector(StyleTag::Accent).GetAsIndirectParentSelector() & StyleSelector::GetTypeSelector<Label>(),
					StyleBlock
					{
						ColorStyleSpec
						{
							Colora(1.0, 1.0, 1.0, 1.0),	// Foreground Color
						}
					}
				)
		);
}

Stylesheet::Stylesheet(Builder &&builder) :
	mBlocksBySelector(move(builder.mBlocksBySelector))
{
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
	return mBlocksBySelector.at(StyleSelector::GetTypeSelector<Root>()).Cascade(GetUniversalBlock());
}

StyleBlock Stylesheet::GetCascadedBlock(const StylableEntity *entity) const
{
	StyleBlock styleBlock;
	
	for (const auto &blockBySelector : mBlocksBySelector)
	{
		if (blockBySelector.first.Selects(entity))
			styleBlock = blockBySelector.second.Cascade(styleBlock);
	}
	
	return styleBlock;
}
