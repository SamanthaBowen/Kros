#include "OutStream.hpp"

using namespace std;
using namespace Unicorn::Utils;
using namespace Unicorn::Aux::Media;

OutStream::OutStream(const shared_ptr<detail::Pipe> &pipe) :
	mPipe(pipe)
{
}

OutStream::OutStream(shared_ptr<detail::Pipe> &&pipe) :
	mPipe(move(pipe))
{
}
