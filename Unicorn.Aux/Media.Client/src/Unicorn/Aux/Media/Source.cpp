#include "Source.hpp"

#include "detail/Pipe.hpp"
#include "DefaultPoolStrategy.hpp"

using namespace std;
using namespace Unicorn::Utils;
using namespace Unicorn::Aux::Media;

unique_ptr<InStream> Source::OpenRead()
{
	return OpenRead(make_unique<DefaultPoolStrategy>());
}

unique_ptr<InStream> Source::OpenRead(unique_ptr<PoolStrategy> &&poolStrategy)
{
	auto pipe = shared_ptr<detail::Pipe>(new detail::Pipe(this, nullptr, move(poolStrategy)));

	HandleOpenRead(std::unique_ptr<OutStream>(new OutStream(pipe)));
	return unique_ptr<InStream>(new InStream(move(pipe)));
}
