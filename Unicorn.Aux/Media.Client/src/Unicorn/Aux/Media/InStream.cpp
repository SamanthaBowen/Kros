#include "InStream.hpp"

using namespace std;
using namespace Unicorn::Utils;
using namespace Unicorn::Aux::Media;

InStream::InStream(const shared_ptr<detail::Pipe> &pipe) :
	mPipe(pipe)
{
}

InStream::InStream(shared_ptr<detail::Pipe> &&pipe) :
	mPipe(move(pipe))
{
}
