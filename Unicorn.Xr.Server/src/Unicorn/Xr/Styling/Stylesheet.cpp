#include "Stylesheet.hpp"

#include "Unicorn/Xr/Reference/Metric.hpp"
#include "Unicorn/Xr/Widgets/Widget.hpp"

#include "Unicorn/Xr/Widgets/Containers/FreeformContainer.hpp"
#include "Unicorn/Xr/Widgets/Containers/LinearContainer.hpp"
#include "Unicorn/Xr/Widgets/Containers/Grid2dContainer.hpp"
#include "Unicorn/Xr/Widgets/Containers/Grid3dContainer.hpp"

using namespace std;
using namespace Unicorn::Aux::Graphics::Colors;
using namespace Unicorn::Xr::Reference;
using namespace Unicorn::Xr::Styling;
using namespace Unicorn::Xr::Widgets;

using namespace Unicorn::Xr::Widgets::Containers;

unordered_map<type_index, bool (*)(const Widget *)> StyleSelector::sIsFunctions;

StyleSelector::StyleSelector(StylePsuedoTag tag) :
	mPsuedoTags({ tag })
{
}

StyleSelector::StyleSelector(type_index type) :
	mTypes({ type })
{
}

StyleSelector StyleSelector::operator &(const StyleSelector &rhs) const&
{
	StyleSelector result;
	
	result.mPsuedoTags.insert(mPsuedoTags.begin(), mPsuedoTags.end());
	result.mPsuedoTags.insert(rhs.mPsuedoTags.begin(), rhs.mPsuedoTags.end());
	result.mTypes.insert(mTypes.begin(), mTypes.end());
	result.mTypes.insert(rhs.mTypes.begin(), rhs.mTypes.end());
	result.mContainerSelector = mContainerSelector ? (rhs.mContainerSelector ? (*mContainerSelector & *rhs.mContainerSelector) : mContainerSelector) : rhs.mContainerSelector;
	
	return result;
}

StyleSelector StyleSelector::operator &(StyleSelector &&rhs) &&
{
	StyleSelector result;
	
	result.mPsuedoTags = move(mPsuedoTags);
	result.mPsuedoTags.insert(rhs.mPsuedoTags.begin(), rhs.mPsuedoTags.end());
	rhs.mPsuedoTags.clear();
	
	result.mTypes = move(mTypes);
	result.mTypes.insert(rhs.mTypes.begin(), rhs.mTypes.end());
	rhs.mTypes.clear();
	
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

bool StyleSelector::Selects(const Widget *widget) const
{
	if (widget)
	{
		for (const auto tag : mPsuedoTags)
			widget->GetHasStylePsuedoTag(tag);
	}
	else if (mPsuedoTags.size() > 0)
		return false;
	
	for (const auto type : mTypes)
	{
		if (!sIsFunctions.at(type)(widget))
			return false;
	}
	
	if (mContainerSelector and !mContainerSelector->Selects(widget))
		return false;
	
	return true;
}

void Stylesheet::Builder::AddBlockImpl(StyleSelector selector, const StyleBlock &block)
{
	if (mBlocksBySelector.count(selector))
		mBlocksBySelector.at(selector) = block.Cascade(mBlocksBySelector.at(selector));
	else
		mBlocksBySelector.emplace(selector, block);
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
							Colora(0.25, 0.25, 0.25, 1.0),	// Foreground
							Colora(0.9, 0.9, 0.9, 1.0)		// Background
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
							PhongMaterialSpec																		// Frame Material
							(
								Colora(0, 0, 0, 1),														// Emmissive Color
								ColoraSpecReferenceComputation(ColoraSpecReference::Background, 1.0),	// Ambient Color
								ColoraSpecReferenceComputation(ColoraSpecReference::Background, 0.5),	// Diffuse Color
								Colora(1, 1, 1, 1),														// Specular Color
								64.0																	// Specular Shininess
							)
						}
					}
				)
				.AddBlock
				(
					StyleSelector::GetTypeSelector<FreeformContainer>().GetAsContainerSelector() & StylePsuedoTag::UserArrangeable,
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
					(StyleSelector::GetTypeSelector<LinearContainer>() & StylePsuedoTag::DirectionHorizontal).GetAsContainerSelector() & StylePsuedoTag::UserArrangeable,
					StyleBlock
					{
						BoxingStyleSpec
						{
							BoxThicknessSpec::Unspecified,													// Margin
							LogicalBoxThickness { { 2*cm, 0*cm }, { 0*cm, 0*cm }, { 0.0625*cm, 0*cm } },	// Padding
							MaterialSpec::Unspecified														// Frame Material
						}
					}
				)
				.AddBlock
				(
					(StyleSelector::GetTypeSelector<LinearContainer>() & StylePsuedoTag::DirectionVertical).GetAsContainerSelector() & StylePsuedoTag::UserArrangeable,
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
					StyleSelector::GetTypeSelector<Grid2dContainer>().GetAsContainerSelector() & StylePsuedoTag::UserArrangeable,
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
					StyleSelector::GetTypeSelector<Grid3dContainer>().GetAsContainerSelector() & StylePsuedoTag::UserArrangeable,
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

StyleBlock Stylesheet::GetCascadedBlock(const Widget *widget) const
{
	StyleBlock styleBlock;
	
	for (const auto &blockBySelector : mBlocksBySelector)
	{
		if (blockBySelector.first.Selects(widget))
			styleBlock = styleBlock.Cascade(blockBySelector.second);
	}
	
	return styleBlock;
}
