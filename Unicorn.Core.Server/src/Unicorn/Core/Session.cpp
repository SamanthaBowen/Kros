#include "Session.hpp"

using namespace std;
using namespace Unicorn::Core;

Session::Session(unordered_set<shared_ptr<Runtime>> &&runtimes) :
	Activity(move(runtimes))
{
}

shared_ptr<Session> Session::GetSession()
{
	return static_pointer_cast<Session>(shared_from_this());
}
