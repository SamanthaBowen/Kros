#include "Stylesheet.hpp"

#include "Unicorn/Xr/Reference/Metric.hpp"
#include "Unicorn/Xr/Widgets/Widget.hpp"

using namespace std;
using namespace Unicorn::Aux::Graphics::Colors;
using namespace Unicorn::Xr::Reference;
using namespace Unicorn::Xr::Styling;
using namespace Unicorn::Xr::Widgets;

unordered_map<type_index, bool (*)(const Widget *)> StyleSelector::sIsFunctions;

StyleSelector::StyleSelector(type_index type) :
	mTypes({ type })
{
}

StyleSelector StyleSelector::operator &(const StyleSelector &rhs) const&
{
	StyleSelector result;
	
	result.mContainerSelector = mContainerSelector ? (rhs.mContainerSelector ? (*mContainerSelector & *rhs.mContainerSelector) : mContainerSelector) : rhs.mContainerSelector;
	result.mTypes.insert(mTypes.begin(), mTypes.end());
	result.mTypes.insert(rhs.mTypes.begin(), rhs.mTypes.end());
	
	return result;
}

StyleSelector StyleSelector::operator &(StyleSelector &&rhs) &&
{
	StyleSelector result;
	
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
	
	result.mTypes = move(mTypes);
	result.mTypes.insert(rhs.mTypes.begin(), rhs.mTypes.end());
	rhs.mTypes.clear();
	
	return result;
}

bool StyleSelector::Selects(const Widget *widget) const
{
	if (mContainerSelector and !mContainerSelector->Selects(widget))
		return false;
	
	for (const auto type : mTypes)
	{
		if (!sIsFunctions.at(type)(widget))
			return false;
	}
	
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
							BoxThickness { 0*cm },														// Padding
							PhongMaterialSpec															// Frame Material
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
