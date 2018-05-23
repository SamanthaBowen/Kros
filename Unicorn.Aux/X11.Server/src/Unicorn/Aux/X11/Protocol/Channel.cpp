#include "Channel.hpp"

#include "BlobReader.hpp"
#include "BlobWriter.hpp"
#include "../SetupHandler.hpp"
#include "SetupRequest.hpp"
#include "Request.hpp"

using namespace std;

using namespace Unicorn::Utils;

using namespace Unicorn::Aux::X11;
using namespace Unicorn::Aux::X11::Protocol;

Channel::Channel
(
	function<bool(void *buf, size_t size)> tryRead,
	function<void(const void *buf, size_t size)> write
) :
	mTryRead(move(tryRead)),
	mWrite(move(write))
{
}

Blob<ArbitrarySize> Channel::Receive(size_t messageSize)
{
	//cout << "Receiving " << messageSize << " bytes... " << flush;

	vector<char> data;
	data.resize(messageSize);

	while (!mTryRead(data.data(), messageSize))
		;

	//cout << "done!" << endl;

	return Blob<ArbitrarySize>(move(data));
}

bool Channel::TryReceive(size_t messageSize, Blob<ArbitrarySize> &out)
{
	vector<char> data;
	data.resize(messageSize);

	if (mTryRead(data.data(), messageSize))
	{
		out = Blob<ArbitrarySize>(move(data));
		return true;
	}
	else
		return false;
}

void Channel::Send(const Blob<ArbitrarySize> &blob)
{
	//cout << "Sending " << blob.size() << " bytes... " << flush;
	mWrite(blob.data(), blob.size());
	//cout << "done!" << endl;
}
