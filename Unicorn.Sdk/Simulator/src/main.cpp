#include <iostream>

#include <Unicorn/Xr/XrSession.hpp>

using namespace std;
using namespace Unicorn::Xr;

int main()
{
	cout << "Dear Princess Celestia," << endl;

	XrSession session;

	cout << "XR Session Started" << endl;

	session.WaitForStop();
	return 0;
}
