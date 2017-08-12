#include <iostream>
#include <string>

#include "Native/NativeRuntime.hpp"
#include "Native/PosixError.hpp"

using namespace std;
using namespace Unicorn::Core::Native;

int main(int argc, char **argv, char *envp[])
{
	cout << "Hello world!" << endl;

	for (int argI = 0; argI < argc; ++argI)
		cout << "Arg " << argI << ": \"" << argv[argI] << "\"" << endl;

	char **envStr = envp;
	int envI = 0;

	while (*envStr != nullptr)
		cout << "Env " << envI++ << ": \"" << *(envStr++) << "\"" << endl;

	try
	{
		NativeRuntime("/bin/echo", {"/bin/echo", "Hello world from Runtime!"}, {}).Start();
	}
	catch (PosixError &ex)
	{
		cout << ex.what() << endl;
		//throw;
	}

	string str;
	cin >> str;

	return 0;
}
