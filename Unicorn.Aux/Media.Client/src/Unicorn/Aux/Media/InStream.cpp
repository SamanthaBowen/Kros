#include "InStream.hpp"

#include "detail/Pipe.hpp"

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

poly_any<Message> InStream::Read()
{
	return mPipe->Read();
}

void InStream::SetConsumerForAll(move_only_function<void (poly_any<Message>)> consumerForAll)
{
	mPipe->SetConsumerForAll(move(consumerForAll));
}
