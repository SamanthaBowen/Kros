#include "InputMethod.hpp"

using namespace std;
using namespace boost::adaptors;
using namespace Unicorn::Aux::Input;

InputMethod::InputMethod(InputMethodBuilder &&builder) :
	mFields(move(builder.mFields))
{
}

optional<reference_wrapper<const any>> InputMethod::TryAccess(Action<void> action) const
{
	if (mFields.count(action))
		return mFields.at(action);
	else
		return nullopt;
}

const any &InputMethod::Access(Action<void> action) const
{
	if (const auto result = TryAccess(action))
		return *result;
	else
		throw out_of_range("Input Method does not have a field for action \"" + to_string(action) + "\".");
}

InputMethod::FieldKeys InputMethod::GetActions() const
{
	return mFields | map_keys;
}
