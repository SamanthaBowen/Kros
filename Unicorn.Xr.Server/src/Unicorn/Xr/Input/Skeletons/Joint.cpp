#define BOOST_BIND_NO_PLACEHOLDERS

#include "Joint.hpp"

using namespace std;
using namespace boost::qvm;
using namespace Unicorn::Aux::Input;
using namespace Unicorn::Xr::Input::Skeletons;

shared_ptr<State<const quat<double>>> Joint::GetBendState() const
{
	return mBendState;
}

void Joint::SetBend(const quat<double> &bend)
{
	mBendState->SetValue(bend);
}
