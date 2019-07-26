#include "SimpleKeyboard.hpp"

#include <Unicorn/Aux/Input/Components/Generic.hpp>

#include "SourceState.hpp"

using namespace std;
using namespace Unicorn::Aux::Input;
using namespace Unicorn::Aux::Input::Components;
using namespace Unicorn::Xr::Input;
using namespace Unicorn::Xr::Sources;

SimpleKeyboard::KeySources::KeySources() :
	Click(make_shared<WrapperSource<bool>>(make_shared<StorageSource<const bool>>(false)))
{
}

void SimpleKeyboard::KeyboardBuilder::AddKeyImpl(Component<void> key)
{
	const auto result = mKeys.emplace(piecewise_construct, tuple(key), tuple());

	if (result.second)
		mControllerBuilder.AddField(key / Generic::Click, make_shared<SourceState<const bool>>(result.first->second.Click));
}

SimpleKeyboard::SimpleKeyboard(KeyboardBuilder &&builder) :
	Controller(move(builder.mControllerBuilder)),
	mKeys(move(builder.mKeys))
{
	for (auto &key : mKeys)
	{
		const auto keyComponent = key.first;

		key.second.Click->AddValueChangedHandler
		(
			[this, keyComponent](const auto oldOpt, const auto newOpt)
			{
				mKeyClickChanged(keyComponent, oldOpt.value_or(false), newOpt.value_or(false));
			}
		);
	}
}

SimpleKeyboard::KeySources &SimpleKeyboard::GetKeySources(Component<void> key)
{
	return mKeys.at(key);
}
