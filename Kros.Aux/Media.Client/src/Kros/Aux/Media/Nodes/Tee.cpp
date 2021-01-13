#define BOOST_BIND_NO_PLACEHOLDERS

#include "Tee.hpp"

#include "Unicorn/Aux/Media/Control/EndOfStream.hpp"

using namespace std;
using namespace std::placeholders;
using namespace Unicorn::Utils;

using namespace Unicorn::Aux::Media;
using namespace Unicorn::Aux::Media::Nodes;

Tee::Tee(size_t outputsCount) :
	mSink(CreateSinkPin(bind(&Tee::HandleOpenWrite, this, _1)))
{
	mSources.reserve(outputsCount);
	mOutputs.reserve(outputsCount);
	
	for (size_t i = 0; i < outputsCount; ++i)
	{
		mSources.push_back(CreateSourcePin(bind(&Tee::HandleOpenRead, this, i, _1)));
		mOutputs.push_back(nullptr);
	}
}

vector<shared_ptr<SourcePin>> Tee::Connect(const shared_ptr<SourcePin> &source)
{
	vector<shared_ptr<SourcePin>> sourcesSp;
	const auto thisSp = weak_from_this().lock();

	mSink->Connect(source);

	for (size_t i = 0; i < mSources.size(); ++i)
		sourcesSp.push_back(shared_ptr<SourcePin>(thisSp, mSources[i].get()));

	return sourcesSp;
}

vector<unique_ptr<InStream>> Tee::Open(const shared_ptr<SourcePin> &source)
{
	vector<unique_ptr<InStream>> inputs;

	mSink->Connect(source);

	for (size_t i = 0; i < mSources.size(); ++i)
		inputs.push_back(mSources[i]->Open());

	return inputs;
}

void Tee::HandleOpenWrite(unique_ptr<InStream> stream)
{
	mInput = move(stream);
	TryHandleOpen();
}

void Tee::HandleOpenRead(size_t index, unique_ptr<OutStream> stream)
{
	mOutputs[index] = move(stream);
	TryHandleOpen();
}

namespace
{
	bool HasAllOutputs(const vector<unique_ptr<OutStream>> &outputs)
	{
		for (const auto &output : outputs)
		{
			if (!output)
				return false;
		}
		
		return true;
	}
}

void Tee::TryHandleOpen()
{
	if (mInput and HasAllOutputs(mOutputs))
		HandleOpen(move(mInput), move(mOutputs));
}

void Tee::HandleOpen(unique_ptr<InStream> input, vector<unique_ptr<OutStream>> outputs)
{
	input->SetConsumerForAll
	(
		[this, outputs { move(outputs) }](auto message)
		{
			Consume(move(message), outputs);
		}
	);
}

void Tee::Consume(poly_any<Message> in, const vector<unique_ptr<OutStream>> &outputs)
{
	for (const auto &output : outputs)
		output->Write(in);
}
