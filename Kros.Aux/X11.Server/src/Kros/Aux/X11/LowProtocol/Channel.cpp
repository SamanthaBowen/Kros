/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#include "Channel.hpp"

#include "BlobReader.hpp"
#include "BlobWriter.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Aux::X11::LowProtocol;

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
