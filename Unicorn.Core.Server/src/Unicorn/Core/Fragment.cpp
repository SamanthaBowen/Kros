#include "Unicorn/Core/Fragment.hpp"

using namespace std;
using namespace Unicorn::Core;

Fragment::Fragment(unordered_set<shared_ptr<Runtime>> &&runtimes) :
	mRuntimes(move(runtimes))
{
}

void Fragment::Start()
{
	for (auto &&runtime : mRuntimes)
		runtime->Start();
}
