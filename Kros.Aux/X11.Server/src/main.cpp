#include <Kros/Aux/X11/Listener.hpp>
#include <iostream>

using namespace std;
using namespace Kros::Aux::X11;

int main(int argc, char **argv)
{
	Listener listener;

	cout << "Kros X11 Server listening on display number " << listener.GetDisplayNumber() << "." << endl;
	listener.Listen();
	return 0;
}
