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
	mStyleSpecified = move(style);
	
	UpdateEffectiveStyle();
}

Style StylableEntity::GetEffectiveStyle() const
{
	return mStyleEffective;
}

bool StylableEntity::GetHasStyleTag(Styling::StyleTag tag) const
{
	return (mStyleSpecified.GetTags().count(tag) > 0);
}

void StylableEntity::UpdateEffectiveStyle()
{
	const auto oldStyle = exchange(mStyleEffective, GetSpecifiedStyle().TryCompute(this).value_or(Style()));
	const Styling::Style &newStyle = mStyleEffective;

	// TODO: This should probably be by RAII, otherwise a thrown exception could cause the thawing to be skipped.
	FreezeLayout();

	HandleEffectiveStyleChanged(oldStyle, newStyle);
	mStyleEffectiveChanged(oldStyle, newStyle);

	Entity::UpdateEffectiveStyle();

	ThawLayout();
}
