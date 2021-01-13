#define BOOST_BIND_NO_PLACEHOLDERS

#include "Filter.hpp"

using namespace std;
using namespace std::placeholders;
using namespace Unicorn::Aux::Media;

Filter::Filter() :
	mSink(CreateSinkPin(bind(&Filter::HandleOpenWrite, this, _1))),
	mSource(CreateSourcePin(bind(&Filter::HandleOpenRead, this, _1)))
{
}

void Filter::HandleOpenWrite(unique_ptr<InStream> stream)
{
	mInput = move(stream);
	TryHandleOpen();
}

void Filter::HandleOpenRead(unique_ptr<OutStream> stream)
{
	mOutput = move(stream);
	TryHandleOpen();
}

void Filter::TryHandleOpen()
{
	if (mInput and mOutput)
		HandleOpen(move(mInput), move(mOutput));
}
