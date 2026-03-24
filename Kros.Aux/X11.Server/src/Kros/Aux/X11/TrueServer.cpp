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

#include "TrueServer.hpp"

#include <iomanip>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <X11/Xauth.h>

#include <Kros/Utils/unaligned.hpp>
#include <Kros/Utils/Math/Functions.hpp>
#include <Kros/Utils/Posix/PosixError.hpp>

#include "Client.hpp"
#include "Server.hpp"
#include "LowProtocol/BlobReader.hpp"
#include "LowProtocol/BlobWriter.hpp"
#include "Protocol/MajorOpcode.hpp"
#include "Protocol/Request.hpp"

using namespace std;
using namespace boost::endian;

using namespace Kros::Utils;
using namespace Kros::Utils::Math;
using namespace Kros::Utils::Text;
using namespace Kros::Utils::Posix;

using namespace Kros::Aux::X11;
using namespace Kros::Aux::X11::LowProtocol;
using namespace Kros::Aux::X11::Protocol;

inline TrueServer::ResponseExpectation::ResponseExpectation
(
	uint64_t sequenceNumber,
	MajorOpcode requestMajorOpcode, uint8_t requestMinorOpcode
) :
	SequenceNumber(sequenceNumber % std::numeric_limits<decltype(SequenceNumber)>::max()),
	RequestMajorOpcode(requestMajorOpcode),
	RequestMinorOpcode(requestMinorOpcode)
{
}

inline TrueServer::ResponseExpectation::ResponseExpectation(TrueServer::ResponseExpectation &&obj) :
	SequenceNumber(obj.SequenceNumber),
	RequestMajorOpcode(obj.RequestMajorOpcode),
	RequestMinorOpcode(obj.RequestMinorOpcode),
	Promise(move(obj.Promise))
{
}

namespace
{
	bool TryRead(int from, void *buf, size_t len)
	{
		if (len <= 0)
			return true;

		int errorNumber = 0;

		auto recvLen = check(recv(from, buf, len, MSG_DONTWAIT | MSG_PEEK), errorNumber);

		switch (errorNumber)
		{
			case 0:
				recvLen = check(recv(from, buf, len, MSG_WAITALL));

				if (recvLen < len)
					throw logic_error("Partial Receive");

				/*
				cout << "t->[";
				cout << setfill('0');
				for (size_t i = 0; i < len; ++i)
					cout << hex << setw(2) << int(((uint8_t*)(buf))[i]) << " ";
				cout << "]" << endl;
				*/

				return true;
			case EWOULDBLOCK:
				return false;
			default:
				throw PosixError(errorNumber);
		}
	}

	void Write(int to, const void *buf, size_t len)
	{
		check(send(to, buf, len, MSG_WAITALL));
	}
}

TrueServer::TrueServer(Server *server, Client *client) :
	mRunning(true),
	mFd(),
	mServer(server),
	mClient(client),
	mRequestSequenceNumber(0)
{
	utf8 x0Path = "/tmp/.X11-unix/X0";

	mFd = socket(AF_UNIX, SOCK_STREAM, 0);
	sockaddr_un socketAddr;
	socketAddr.sun_family = AF_UNIX;
	strncpy(socketAddr.sun_path, x0Path.c_str(), sizeof(socketAddr.sun_path)/sizeof(char));

	check(connect(mFd, (const sockaddr*)(&socketAddr), sizeof(socketAddr)));

	mChannel =
		make_unique<Channel>
		(
			[this](auto b, auto s) { return TryRead(mFd, b, s); },
			[this](auto b, auto s) { Write(mFd, b, s); }
		);

	//fcntl(mFd, F_SETFD, O_NONBLOCK);
}

TrueServer::~TrueServer()
{
	mRunning = false;
	mThread.join();
	close(mFd);
}

unique_ptr<SetupResponse> TrueServer::Setup(const SetupRequest &setupRequest)
{
	SendSetupRequest(setupRequest);

	auto response = ReceiveSetupResponse();

	if (response->GetResult() == SetupResult::Success)
		mThread = thread(&TrueServer::HandleThread, this);

	return response;
}

void TrueServer::SendWithoutExpectingReply(const Request &request)
{
	SendRequest(request);
}

future<unique_ptr<Response>> TrueServer::SendExpectingReply(const Request &request)
{
	ResponseExpectation expectation
	(
		request.GetSequenceNumber(),
		request.GetMajorOpcode(),
		request.GetMinorOpcodeByte()
	);

	auto future = expectation.Promise.get_future();

	mExpectations.push(move(expectation));
	SendRequest(request);
	return future;
}

unique_ptr<Response> TrueServer::TryGetUnexpectedResponse()
{
	unique_ptr<Response> response;

	if (mUnexpectedResponses.pop(response))
		return response;
	else
		return nullptr;
}

void TrueServer::HandleThread()
{
	// Reference: https://www.x.org/releases/X11R7.7/doc/xproto/x11protocol.html

	while (mRunning)
	{
		// Process Queues

		{
			auto mutableView = mExpectations.make_mutable_view();

			if (mutableView.size())
			{
				// TODO: Only create mutable view if not-empty.

				ResponseExpectation expectation(move(mutableView.front()));
				mutableView.pop();

				const auto sequenceNumberPart = expectation.SequenceNumber;

				mInternalExpectations.emplace(sequenceNumberPart, move(expectation));
			}
		}

		{
			RawResponsePtr responseRaw;

			if (TryReceiveRawResponse(responseRaw))
			{
				if (auto replyRaw = get_if<unique_ptr<RawReply>>(&responseRaw))
				{
					const auto sequenceNumberPart = (*replyRaw)->SequenceNumberPart;

					if (mInternalExpectations.count(sequenceNumberPart))
					{
						auto &expectation = mInternalExpectations.at(sequenceNumberPart);

						if (expectation.RequestMinorOpcode == uint8_t(Glx::MinorOpcode::GetFBConfigs))
						{
							BlobWriter writer(mClient->GetEndian());

							writer.Write((*replyRaw)->Type);
							writer.Write((*replyRaw)->Data0);
							writer.Write((*replyRaw)->SequenceNumberPart);
							writer.Write(uint32_t(divide_round_away_from_zero(max<ssize_t>(0, (*replyRaw)->Data1.size() - 24), 4)));
							writer.Write((*replyRaw)->Data1);

							const auto blob = writer.Build();

							/*
							cout << endl;
							cout << "t->s[";
							cout << setfill('0') << hex;
							for (auto x = blob.data(); x < blob.data() + blob.size(); ++x)
								cout << setw(2) << int(uint8_t(*x)) << " ";
							cout << "]" << endl;
							*/
						}

						expectation.Promise.set_value
						(
							mClient->GetServer().Deserialize
							(
								*mClient, **replyRaw,
								expectation.RequestMajorOpcode, expectation.RequestMinorOpcode
							)
						);
						mInternalExpectations.erase(sequenceNumberPart);
					}
					else
					{
						mUnexpectedResponses.push(mClient->GetServer().Deserialize(*mClient, **replyRaw));
						mClient->HandleUnexpectedResponse();
					}
				}
				else if (auto errorRaw = get_if<unique_ptr<RawError>>(&responseRaw))
				{
					const auto sequenceNumberPart = (*errorRaw)->SequenceNumberPart;

					if (mInternalExpectations.count(sequenceNumberPart))
					{
						auto &expectation = mInternalExpectations.at(sequenceNumberPart);

						expectation.Promise.set_value
						(
							mClient->GetServer().Deserialize
							(
								*mClient, **errorRaw
							)
						);
						mInternalExpectations.erase(sequenceNumberPart);
					}
					else
					{
						mUnexpectedResponses.push(mClient->GetServer().Deserialize(*mClient, **errorRaw));
						mClient->HandleUnexpectedResponse();
					}
				}
				else if (auto eventRaw = get_if<unique_ptr<RawEvent>>(&responseRaw))
				{
					mUnexpectedResponses.push(mClient->GetServer().Deserialize(*mClient, **eventRaw));
					mClient->HandleUnexpectedResponse();
				}
				else
					throw logic_error("Internal Kros Error");
			}
		}
	}
}

uint64_t TrueServer::GetFullSequenceNumber(uint16_t part) const
{
	if (part <= mRequestSequenceNumber)
		return (0xffff'ffff'ffff'0000 & mRequestSequenceNumber) | part;
	else
	{
		return
			((0xffff'ffff'ffff'0000 & mRequestSequenceNumber) - 0x1'0000) |
			part;
	}
}

namespace
{
	void Write(BlobWriter &writer, order out)
	{
		switch (out)
		{
			case order::big:
				writer.Write('B');
				return;
			case order::little:
				writer.Write('l');
				return;
		}

		// TODO: Error.
	}
}

void TrueServer::SendSetupRequest(const SetupRequest &setupRequest)
{
	mEndian = setupRequest.mData.ByteOrder;

	auto blobWriter = BlobWriter(mEndian);

	const uint16_t authProtocolLen = setupRequest.mData.AuthenticationProtocol.size();
	const uint16_t authDataLen = setupRequest.mData.AuthenticationData.size();

	Write(blobWriter, setupRequest.mData.ByteOrder);
	blobWriter.Write(setupRequest.mData.Pad0);
	blobWriter.Write(setupRequest.mData.Version.Major);
	blobWriter.Write(setupRequest.mData.Version.Minor);
	blobWriter.Write(authProtocolLen);
	blobWriter.Write(authDataLen);
	blobWriter.Write(setupRequest.mData.Pad1);

	blobWriter.Write(array_view(setupRequest.mData.AuthenticationProtocol.data(), authProtocolLen));
	blobWriter.Write(array_view(setupRequest.mData.AuthenticationData.data(), authDataLen));
	blobWriter.Write(array_view(setupRequest.mData.Extra.data(), setupRequest.mData.Extra.size()));

	mChannel->Send(blobWriter.Build());
}

unique_ptr<SetupResponse> TrueServer::ReceiveSetupResponse()
{
	auto setupResponse = make_unique<SetupResponse>();

	auto headerReader = BlobReader(mChannel->Receive(1 + 1 + 2 + 2 + 2), mEndian);

	uint8_t reasonLen;

	headerReader.Read((uint8_t &)(setupResponse->mData.Result));
	headerReader.Read(reasonLen);
	headerReader.Read(setupResponse->mData.Version.Major);
	headerReader.Read(setupResponse->mData.Version.Minor);
	headerReader.Read(setupResponse->mData.AdditionalWordCount);

	const size_t additionalSize = 4 * setupResponse->mData.AdditionalWordCount;

	{
		auto additionalReader = BlobReader(mChannel->Receive(additionalSize), mEndian);

		setupResponse->mData.Reason.resize(reasonLen);
		additionalReader.Read(setupResponse->mData.Reason.data(), reasonLen);

		if (setupResponse->mData.Result == SetupResult::Success)
			setupResponse->ReadSuccessData(*mServer, additionalReader);

		additionalReader.Read(setupResponse->mExtra, additionalReader.GetBytesLeft());
	}

	return setupResponse;
}

void TrueServer::SendRequest(const Request &request)
{
	unique_ptr<const RawRequest> requestRaw = request.Serialize(*mClient);

	BlobWriter writer(mEndian);

	writer.Write(uint8_t(requestRaw->MajorOpcode));
	writer.Write(requestRaw->Data0);

	if ((requestRaw->Data1.size() % 4) != 0)
		throw logic_error("Unaligned Request Data");

	writer.Write(uint16_t(divide_round_away_from_zero(4 + requestRaw->Data1.size(), 4)));
	writer.Write(requestRaw->Data1);

	auto blob = writer.Build();

	/*
	if (request.GetMajorOpcode() == MajorOpcode::GetInputFocus)
	{
		cout << "s->t[";
		cout << setfill('0') << hex;
		for (auto x = blob.data(); x < blob.data() + blob.size(); ++x)
			cout << setw(2) << int(uint8_t(*x)) << " ";
		cout << "]" << endl;
	}
	*/

	mChannel->Send(blob);

	mRequestSequenceNumber = requestRaw->SequenceNumber;
}

unique_ptr<Response> TrueServer::TryReceiveResponse()
{
	RawResponsePtr response;

	if (TryReceiveRawResponse(response))
		return mClient->GetServer().Deserialize(*mClient, response);
	else
		return nullptr;
}

bool TrueServer::TryReceiveRawResponse(RawResponsePtr& out)
{
	Blob<4> header;

	if (mChannel->TryReceive(header))
	{
		ResponseType responseType;

		BlobReader headerReader(header, mEndian);

		Blob<28> body = mChannel->Receive<28>();
		BlobReader bodyReader(body, mEndian);

		headerReader.Read(responseType);

		switch (responseType)
		{
			case ResponseType::Reply:
			{
				auto reply = make_unique<RawReply>();

				reply->Type = responseType;
				headerReader.Read(reply->Data0);
				headerReader.Read(reply->SequenceNumberPart);

				uint32_t additionalWordCount;

				bodyReader.Read(additionalWordCount);

				Blob<24> data1a;
				bodyReader.Read(data1a);

				/*
				//if (Glx::MinorOpcode(reply->Data0.data()[0]) == Glx::MinorOpcode::GetFBConfigs)
				{
					cout << endl;
					cout << "GLX HACK TEST" << endl;

					BlobReader glxHackReader(data1a, mEndian);
					uint32_t glxHackObjs, glxHackProps;
					glxHackReader.Read(glxHackObjs);
					glxHackReader.Read(glxHackProps);

					cout << "OBJS:  " << glxHackObjs << endl;
					cout << "PROPS: " << glxHackProps << endl;
					cout << "WORDS: " << additionalWordCount << endl;
				}
				*/

				/*
				if (4 * additionalWordCount >= 54776)
				{
					cout << "GLX HACK TEST" << endl;

					cout << "Phase 1" << endl;
					Blob<ArbitrarySize> x = mChannel->Receive(54776);
					cout << "Phase 2" << endl;
					Blob<ArbitrarySize> y = mChannel->Receive((4 * additionalWordCount) - 54776);
					cout << "WELL SHOOT" << endl;

					terminate();
				}
				*/

				Blob<ArbitrarySize> data1b = mChannel->Receive(4 * additionalWordCount);

				BlobWriter data1Writer(mEndian);
				data1Writer.Write(data1a);
				data1Writer.Write(data1b);

				reply->Data1 = data1Writer.Build();

				out = move(reply);
				return true;
			}
				break;
			case ResponseType::Error:
			{
				auto error = make_unique<RawError>();

				error->Type = responseType;
				headerReader.Read(error->ErrorCode);
				headerReader.Read(error->SequenceNumberPart);

				bodyReader.Read(error->ResourceId);
				bodyReader.Read(error->MinorOpcode);
				bodyReader.Read(error->MajorOpcode);
				bodyReader.Read(error->Pad0);
				bodyReader.Read(error->Pad1);

				out = move(error);
				return true;
			}
				break;
			// TODO: Rename GeGeneric to GenericEvent
			case ResponseType::GeGeneric:
			{
				cout << "XGE Event" << endl;
				std::terminate();
			}
				break;
			default:
			{
				auto event = make_unique<RawEvent>();

				event->Type = responseType;
				headerReader.Read(event->Data0);
				headerReader.Read(event->SequenceNumberPartBlob);

				bodyReader.Read(event->Data1);

				out = move(event);
				return true;
			}
				break;
		}
	}
	else
		return false;
}
