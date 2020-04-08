#include "StylableEntity.hpp"

using namespace std;
using namespace Unicorn::Utils::Text;
using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Styling;

StylableEntity::StylableEntity(const utf8 &name) :
	Entity(name)
{
}

StylableEntity::StylableEntity(utf8 &&name) :
	Entity(move(name))
{
}

const Styling::StyleSpec &StylableEntity::GetSpecifiedStyle() const
{
	return mStyleSpecified;
}

void StylableEntity::SetSpecifiedStyle(Styling::StyleSpec style)
{
	CacheEffectiveStyleTree();
	
	mStyleSpecified = move(style);
	
	OnEffectiveStyleChanged();
}

Style StylableEntity::GetEffectiveStyle() const
{
	if (const auto style = GetSpecifiedStyle().TryCompute(this))
		return *style;
	else
		return Style();
}

bool StylableEntity::GetHasStyleTag(Styling::StyleTag tag) const
{
	return (mStyleSpecified.GetTags().count(tag) > 0);
}

namespace
{
	// HACK: Handling Effective Style changes is super broken and this is a way to prevent crashes in certain cases.
	template <typename T>
	unique_ptr<T> pointer_or_default_value(StylableEntity *entity, unique_ptr<T> &&ptr)
	{
		if (ptr)
			return forward<unique_ptr<T>>(ptr);
		else
			return make_unique<T>(entity->GetEffectiveStyle());
	}
}

void StylableEntity::OnEffectiveStyleChanged()
{
	// TODO: A more robust way of handle the event.
	/*
	if (!mStyleEffectiveOldCache)
		throw logic_error("Internal Unicorn Error: Unicorn.Xr's fragile implementation of the EffectiveStyleChanged event doesn't support Style changes occuring during a EffectiveStyleChanged event.");
	*/

	const auto oldStylePtr = pointer_or_default_value(this, exchange(mStyleEffectiveOldCache, nullptr));

	const Styling::Style &oldStyle = *oldStylePtr;
	const Styling::Style &newStyle = GetEffectiveStyle();

	// TODO: This should probably be by RAII, otherwise a thrown exception could cause the thawing to be skipped.
	FreezeLayout();

	HandleEffectiveStyleChanged(oldStyle, newStyle);
	mStyleEffectiveChanged(oldStyle, newStyle);

	Entity::OnEffectiveStyleChanged();

	ThawLayout();
}

void StylableEntity::CacheEffectiveStyle()
{
	// TODO: A more robust way of handle the event.
	/*
	if (mStyleEffectiveOldCache)
		throw logic_error("Internal Unicorn Error: Unicorn.Xr's fragile implementation of the EffectiveStyleChanged event doesn't support Style changes occuring during a EffectiveStyleChanged event.");
	*/
	
	mStyleEffectiveOldCache = make_unique<Style>(GetEffectiveStyle());
}
