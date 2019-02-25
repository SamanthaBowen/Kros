#include "InputSyncronizer.hpp"

#include <boost/dynamic_bitset.hpp>

#include "DefaultPoolStrategy.hpp"

using namespace std;
using namespace std::chrono;
using namespace Unicorn::Utils;
using namespace Unicorn::Aux::Media;

using boost::dynamic_bitset;

void InputSyncronizer::Node::HandleOpenWrite(unique_ptr<InStream> stream)
{
	Input = move(stream);
}

void InputSyncronizer::Node::HandleOpenRead(unique_ptr<OutStream> stream)
{
	Output = move(stream);
}

InputSyncronizer::InputSyncronizer() :
	mContinueStreaming(false)
{
}

InputSyncronizer::~InputSyncronizer()
{
	mContinueStreaming = false;

	if (mThread.joinable())
		mThread.join();
}

vector<unique_ptr<InStream>> InputSyncronizer::Syncronize(vector<unique_ptr<InStream>> &&streams)
{
	vector<unique_ptr<InStream>> result;

	mNodes.resize(streams.size());
	result.reserve(mNodes.size());

	for (size_t i = 0; i < mNodes.size(); ++i)
	{
		auto &stream = streams[i];
		auto &node = mNodes[i];

		node.AddInput(move(stream));
		result.push_back(node.OpenRead());
	}

	mContinueStreaming = true;
	mThread = thread(&InputSyncronizer::HandleStreaming, this);

	return result;
}

void InputSyncronizer::HandleStreaming()
{
	const size_t nodesCount = mNodes.size();
	vector<steady_clock::duration> messagesStreamTimestamps(nodesCount, steady_clock::duration::zero());
	vector<optional<MessageReadHandle>> messages(nodesCount);
	dynamic_bitset nodesEnded(nodesCount);

	while (mContinueStreaming)
	{
		for (size_t i = 0; i < nodesCount; ++i)
		{
			if (!mContinueStreaming)
				break;

			auto &messageHandle = messages[i];

			if (messageHandle == nullopt)
			{
				messageHandle = mNodes[i].Input->TryReadAny();

				if (messageHandle)
				{
					const Message *message = messageHandle.value();

					if (const auto messageEos = dynamic_cast<const EndOfStream *>(message))
					{
						messagesStreamTimestamps[i] = steady_clock::duration::max();
						nodesEnded[i] = true;
					}
					else
						messagesStreamTimestamps[i] = message->GetStreamTimestamp();
				}
			}
		}

		const steady_clock::duration streamTimestampSynced =
			*min_element(messagesStreamTimestamps.begin(), messagesStreamTimestamps.end());

		for (size_t i = 0; i < nodesCount; ++i)
		{
			if (!mContinueStreaming)
				break;

			if (messages[i].has_value() and (messagesStreamTimestamps[i] <= streamTimestampSynced))
			{
				mNodes[i].Output->Write(*(messages[i].value()));

				messages[i] = nullopt;
			}
		}

		if (nodesEnded.all())
			mContinueStreaming = false;
	}
}
