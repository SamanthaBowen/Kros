#include <iostream>

#include "Kros/Core/Contexts/Context.hpp"

using namespace std;
using namespace Kros::Core;
using namespace Kros::Core::Expressions;

int main(int argc, char **argv)
{
	cout << "Running main()." << endl;
	const auto context = Context::GetCurrent();
	cout << "context = " << context.get() << endl;
	cout << "appinstance = " << context->GetAppInstance().get() << endl;
	cout << "domain = " << context->GetDomain().get() << endl;

	return 0;
}
