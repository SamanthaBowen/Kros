#include <Unicorn/Core/Unit.hpp>

using namespace std;
using namespace Unicorn::Core;

Unit::Unit(unordered_set<shared_ptr<Runtime>> &&runtimes) :
	mRuntimes(move(runtimes))
{
}

void Unit::Start()
{
	for (auto &&runtime : mRuntimes)
		runtime->Start();
}
