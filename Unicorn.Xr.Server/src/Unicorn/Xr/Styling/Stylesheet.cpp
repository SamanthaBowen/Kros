#include "Stylesheet.hpp"

#include "Unicorn/Xr/Widgets/Widget.hpp"

using namespace std;
using namespace Unicorn::Xr::Styling;
using namespace Unicorn::Xr::Widgets;

unordered_map<type_index, bool (*)(const Widget *)> StyleSelector::sIsFunctions;

StyleSelector::StyleSelector(type_index type) :
	mType(type)
{
}

bool StyleSelector::Selects(const Widget *widget) const
{
	if (mType)
	{
		if (!sIsFunctions.at(*mType)(widget))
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

Stylesheet::Stylesheet() :
	Stylesheet
	(
		Builder()
			.AddBlock
			(
				StyleSelector::GetUniversalSelector(),
				StyleBlock
				{
					/*
					FlowStyleSpec
					{
						Orientation::Horizontal,
						HorizontalFlow::LtrTtb,
						VerticalFlow::TtbLtr
					},
					BoxingStyleSpec
					{
						BoxThickness { 0.0625*cm, 0.0625*cm, 0.0625*cm, 0.0625*cm, 0*cm, 0*cm },	// Margin
						BoxThickness { 0*cm },														// Padding
						// TODO: FrameMaterial
					}
					*/
				}
			)
	)
{
}

Stylesheet::Stylesheet(Builder &&builder) :
	mBlocksBySelector(move(builder.mBlocksBySelector))
{
	if (!mBlocksBySelector.count(StyleSelector::GetUniversalSelector()))
		throw logic_error("Non universal block, despite the fact they shouldn't exist yet.");
}

bool Stylesheet::GetIsFullySpecified() const
{
	return GetUniversalBlock().GetIsFullySpecified();
}

StyleBlock Stylesheet::GetUniversalBlock() const
{
	return mBlocksBySelector.at(StyleSelector::GetUniversalSelector());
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
