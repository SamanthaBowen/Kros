#include "Controller.hpp"

using namespace std;
using namespace Unicorn::Aux::Input;

Controller::Controller(ControllerBuilder &&builder) :
	mFields(move(builder.mFields))
{
}

const any &Controller::Access(const Path<void> &path) const
{
	for (Path<void> p = path; !p.empty(); p = p.parent_path())
	{
		if (mFields.count(p))
			return mFields.at(p);
	}

	throw out_of_range("Controller does not have a component at that path.");
}

/*
any &Controller::Access(const Path<void> &path)
{
	for (Path<void> p = path; !p.empty(); p = p.parent_path())
	{
		if (mFields.count(p))
			return mFields.at(p);
	}

	throw out_of_range("Controller does not have a component at that path.");
}
*/
