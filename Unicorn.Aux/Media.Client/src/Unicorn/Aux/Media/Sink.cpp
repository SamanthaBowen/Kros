#include "Sink.hpp"

#include "detail/Pipe.hpp"
#include "DefaultPoolStrategy.hpp"

using namespace std;
using namespace Unicorn::Utils;
using namespace Unicorn::Aux::Media;

void Sink::AddInput(unique_ptr<InStream> &&input)
{
	HandleOpenWrite(move(input));
}

unique_ptr<OutStream> Sink::OpenWrite()
{
	return OpenWrite(make_unique<DefaultPoolStrategy>());
}

unique_ptr<OutStream> Sink::OpenWrite(unique_ptr<PoolStrategy> &&poolStrategy)
{
	auto pipe = shared_ptr<detail::Pipe>(new detail::Pipe(nullptr, this, move(poolStrategy)));

	AddInput(unique_ptr<InStream>(new InStream(pipe)));
	return unique_ptr<OutStream>(new OutStream(move(pipe)));
}
