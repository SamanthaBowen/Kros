#define BOOST_BIND_NO_PLACEHOLDERS

#include "DynamicTee.hpp"

#include "Unicorn/Aux/Media/Control/EndOfStream.hpp"

using namespace std;
using namespace std::placeholders;
using namespace Unicorn::Utils;

using namespace Unicorn::Aux::Media;
using namespace Unicorn::Aux::Media::Nodes;

DynamicTee::DynamicTee() :
	mSink(CreateSinkPin(bind(&DynamicTee::HandleOpenWrite, this, _1)))
{
}

unique_ptr<SourcePin> DynamicTee::CreateSourcePin()
{
	return Node::CreateSourcePin(bind(&DynamicTee::HandleOpenRead, this, _1));
}

void DynamicTee::ConnectImpl(const shared_ptr<SourcePin> &source)
{
	mSink->Connect(source);
}

void DynamicTee::HandleOpenWrite(unique_ptr<InStream> stream)
{
	mInput = move(stream);
	mInput->SetConsumerForAll(bind(&DynamicTee::Consume, this, _1));
}

void DynamicTee::HandleOpenRead(unique_ptr<OutStream> stream)
{
	scoped_lock lk(mStreamMutexes);

	mOutputs.push_back(move(stream));
}

void DynamicTee::Consume(poly_any<Message> in)
{
	// TODO: This should remove outputs that have broken pipes.

	scoped_lock lk(mStreamMutexes);

	for (const auto &output : mOutputs)
		output->Write(in);
}
