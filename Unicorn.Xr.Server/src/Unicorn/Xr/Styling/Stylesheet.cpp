#include "Stylesheet.hpp"

#include "Unicorn/Xr/Reference/Metric.hpp"
#include "Unicorn/Xr/Widgets/Widget.hpp"

#include "Unicorn/Xr/Widgets/Containers/FreeformContainer.hpp"
#include "Unicorn/Xr/Widgets/Containers/LinearContainer.hpp"
#include "Unicorn/Xr/Widgets/Containers/Grid2dContainer.hpp"
#include "Unicorn/Xr/Widgets/Containers/Grid3dContainer.hpp"
#include "Unicorn/Xr/Widgets/Containers/BookContainer.hpp"
#include "Unicorn/Xr/Widgets/Features/TextField.hpp"

using namespace std;
using namespace Unicorn::Aux::Graphics::Colors;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Reference;
using namespace Unicorn::Xr::Styling;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Xr::Widgets::Features;

unordered_map<type_index, bool (*)(const StylableEntity *)> StyleSelector::sIsFunctions;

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
	
	result.mContainerSelector = mContainerSelector ? (rhs.mContainerSelector ? (*mContainerSelector & *rhs.mContainerSelector) : mContainerSelector) : rhs.mContainerSelector;
	
	return result;
}

StyleSelector StyleSelector::operator &(StyleSelector &&rhs) &&
{
	StyleSelector result;
	
	result.mTags = Merge(move(mTags), move(rhs.mTags));
	result.mPseudoTags = Merge(move(mPseudoTags), move(rhs.mPseudoTags));
	result.mTypes = Merge(move(mTypes), move(rhs.mTypes));
	
	if (mContainerSelector and rhs.mContainerSelector)
	{
		result.mContainerSelector = *move(mContainerSelector) & *move(rhs.mContainerSelector);
		mContainerSelector = nullptr;
		rhs.mContainerSelector = nullptr;
	}
	else if (mContainerSelector)
		result.mContainerSelector = move(mContainerSelector);
	else if (rhs.mContainerSelector)
		result.mContainerSelector = move(rhs.mContainerSelector);
	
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
	
	if (const auto widget = dynamic_cast<const Widget *>(entity))
	{
		if (mContainerSelector and !mContainerSelector->Selects(widget->GetContainer()))
			return false;
	}
	else if (mContainerSelector)
		return false;
	
	return true;
}

string StyleSelector::to_string() const
{
	if (*this == GetUniversalSelector())
		return "*";
	
	stringstream builder;
	
	if (mContainerSelector)
		builder << mContainerSelector->to_string() << " > ";
	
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

void Stylesheet::Builder::AddBlockImpl(StyleSelector selector, const StyleBlock &block)
{
	if (mBlocksBySelector.count(selector))
		mBlocksBySelector.at(selector) = block.Cascade(mBlocksBySelector.at(selector));
	else
		mBlocksBySelector.emplace(selector, block);
}

namespace
{
	constexpr auto BackgroundPhongMaterial =
		PhongMaterialSpec
		(
			Colora(0, 0, 0, 1),														// Emmissive Color
			ColoraSpecReferenceComputation(ColoraSpecReference::Background, 1.0),	// Ambient Color
			ColoraSpecReferenceComputation(ColoraSpecReference::Background, 0.5),	// Diffuse Color
			Colora(1, 1, 1, 1),														// Specular Color
			64.0																	// Specular Shininess
		);
	
	constexpr auto BackgroundSolidMaterial =
		SolidColorMaterialSpec(ColoraSpecReference::Background);
	
	constexpr auto AccentPhongMaterial =
		PhongMaterialSpec
		(
			ColoraSpecReferenceComputation(ColoraSpecReference::Accent, 0.5),	// Emmissive Color
			ColoraSpecReferenceComputation(ColoraSpecReference::Accent, 1.0),	// Ambient Color
			ColoraSpecReferenceComputation(ColoraSpecReference::Accent, 0.5),	// Diffuse Color
			Colora(1, 1, 1, 1),														// Specular Color
			64.0																	// Specular Shininess
		);
}

shared_ptr<Stylesheet> Stylesheet::CreateDefaultStylesheet()
{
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
							Colora(0.25,	0.25,	0.25,	1.0),	// Foreground
							Colora(0.9,		0.9,	0.9,	1.0),	// Background
							Colora(0.25,	0.25,	1.0,	1.0)	// Accent
						},
						ModelStyleSpec
						{
							BackgroundPhongMaterial,	// Foreground Material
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
							BoxThickness { { 0.0625*cm, 0.0625*cm }, { 0.0625*cm, 0.0625*cm }, { 0*cm, 0*cm } },	// Margin
							BoxThickness { 0*cm },																	// Padding
							BackgroundPhongMaterial																	// Frame Material
						},
						TextStyleSpec
						{
							1.75*cm	// Font Size
						}
					}
				)
				.AddBlock
				(
					StyleSelector::GetTypeSelector<FreeformContainer>().GetAsContainerSelector() & StylePseudoTag::UserArrangeable,
					StyleBlock
					{
						BoxingStyleSpec
						{
							BoxThicknessSpec::Unspecified,													// Margin
							LogicalBoxThickness { { 2*cm, 2*cm }, { 2*cm, 2*cm }, { 0.0625*cm, 0*cm } },	// Padding
							MaterialSpec::Unspecified														// Frame Material
						}
					}
				)
				// TODO: Selector |
				.AddBlock
				(
					StyleSelector::GetTypeSelector<FreeformContainer>().GetAsContainerSelector() & StylePseudoTag::UserArrangeable,
					StyleBlock
					{
						BoxingStyleSpec
						{
							BoxThicknessSpec::Unspecified,													// Margin
							LogicalBoxThickness { { 2*cm, 2*cm }, { 2*cm, 2*cm }, { 0.0625*cm, 0*cm } },	// Padding
							MaterialSpec::Unspecified														// Frame Material
						}
					}
				)
				.AddBlock
				(
					StyleSelector::GetTypeSelector<BookContainer>().GetAsContainerSelector() &
					StylePseudoTag::UserArrangeable,
					StyleBlock
					{
						BoxingStyleSpec
						{
							BoxThicknessSpec::Unspecified,													// Margin
							LogicalBoxThickness { { 2*cm, 2*cm }, { 2*cm, 2*cm }, { 0.0625*cm, 0*cm } },	// Padding
							MaterialSpec::Unspecified														// Frame Material
						}
					}
				)
				.AddBlock
				(
					(StyleSelector::GetTypeSelector<LinearContainer>() & StylePseudoTag::DirectionVertical).GetAsContainerSelector() & StylePseudoTag::UserArrangeable,
					StyleBlock
					{
						BoxingStyleSpec
						{
							BoxThicknessSpec::Unspecified,													// Margin
							LogicalBoxThickness { { 0*cm, 0*cm }, { 0*cm, 2*cm }, { 0.0625*cm, 0*cm } },	// Padding
							MaterialSpec::Unspecified														// Frame Material
						}
					}
				)
				// TODO: Selector |
				.AddBlock
				(
					StyleSelector::GetTypeSelector<Grid2dContainer>().GetAsContainerSelector() & StylePseudoTag::UserArrangeable,
					StyleBlock
					{
						BoxingStyleSpec
						{
							BoxThicknessSpec::Unspecified,													// Margin
							LogicalBoxThickness { { 0*cm, 0*cm }, { 0*cm, 2*cm }, { 0.0625*cm, 0*cm } },	// Padding
							MaterialSpec::Unspecified														// Frame Material
						}
					}
				)
				.AddBlock
				(
					StyleSelector::GetTypeSelector<Grid3dContainer>().GetAsContainerSelector() & StylePseudoTag::UserArrangeable,
					StyleBlock
					{
						BoxingStyleSpec
						{
							BoxThicknessSpec::Unspecified,													// Margin
							LogicalBoxThickness { { 0*cm, 0*cm }, { 0*cm, 2*cm }, { 0.0625*cm, 0*cm } },	// Padding
							MaterialSpec::Unspecified														// Frame Material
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
