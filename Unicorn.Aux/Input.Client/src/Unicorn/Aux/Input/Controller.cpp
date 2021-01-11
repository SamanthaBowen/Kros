#include "Controller.hpp"

using namespace std;
using namespace Unicorn::Aux::Input;

Controller::Controller(ControllerBuilder &&builder) :
	mFields(move(builder.mFields))
{
}

const std::any *Controller::TryAccess(const Path<void> &path) const
{
	for (Path<void> p = path; !p.empty(); p = p.parent_path())
	{
		if (mFields.count(p))
		{
			const auto pLength = p.length();

			if (pLength == path.length())
				return &(mFields.at(p).Access());
			else
				return mFields.at(p).TryAccess(Path<void>(path.begin() + pLength, path.end()));
		}
	}

	return nullptr;
}

const any &Controller::Access(const Path<void> &path) const
{
	if (const auto result = TryAccess(path))
		return *result;
	else
		throw out_of_range("Controller does not have a field at path \"" + to_string(path) + "\".");
}
