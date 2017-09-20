#include "Session.hpp"

using namespace std;
using namespace Unicorn::Core;

Session::Session(unordered_set<shared_ptr<Runtime>> &&runtimes) :
	Activity(move(runtimes))
{
}
