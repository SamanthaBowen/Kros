#include "SetupRequest.hpp"

using namespace std;

using namespace Unicorn::Aux::X11;
using namespace Unicorn::Aux::X11::Protocol;

SetupRequest::~SetupRequest()
{
	for (size_t i = 0; i < mData.AuthenticationData.length(); ++i)
		mData.AuthenticationData[i] = 0;
}
