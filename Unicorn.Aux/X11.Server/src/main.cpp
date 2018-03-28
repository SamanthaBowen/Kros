#include <Unicorn/Aux/X11/Listener.hpp>
#include <iostream>

using namespace std;
using namespace Unicorn::Aux::X11;

int main(int argc, char **argv)
{
	Listener listener;

	cout << "Unicorn X11 Server listening on display number " << listener.GetDisplayNumber() << "." << endl;
	listener.Listen();
	return 0;
}
