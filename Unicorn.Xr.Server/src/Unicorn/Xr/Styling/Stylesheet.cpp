#include "Stylesheet.hpp"

#include "Unicorn/Xr/Widgets/Widget.hpp"

using namespace std;
using namespace Unicorn::Xr::Styling;
using namespace Unicorn::Xr::Widgets;

StyleSelector StyleSelector::GetUniversal()
{
	return StyleSelector();
}

bool Stylesheet::GetIsFullySpecified() const
{
	return mUniversal.GetIsFullySpecified();
}

StyleBlock Stylesheet::Cascade(const Widgets::Widget *widget) const
{
	if (const auto parent = widget->GetParent())
		return CascadeImpl(widget, parent).Cascade(parent->GetEffectiveStyle());
	else
		return CascadeImpl(widget, nullptr);
}

StyleBlock Stylesheet::CascadeImpl(const Widget *widget, const Widget *cascadeIterator)
{
	shared_ptr<const Stylesheet> previousStylesheet;
	
	while (cascadeIterator != nullptr)
	{
		if (previousStylesheet = cascadeIterator->GetSpecifiedStylesheet())
		{
			if (previousStylesheet.get() != this)
				break;
		}
		
		cascadeIterator = cascadeIterator->GetParent();
	}
	
	StyleBlock block = mUniversal;
	
	if (previousStylesheet)
		block = block.Cascade(cascadeIterator->CascadeImpl(widget, cascadeIterator->GetParent()));
	
	return block;
}
