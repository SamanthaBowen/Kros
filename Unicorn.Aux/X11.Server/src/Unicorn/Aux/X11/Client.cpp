#include "Client.hpp"

#include <unistd.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <X11/Xauth.h>

#include <Unicorn/Utils/unaligned.hpp>
#include <Unicorn/Utils/Posix/PosixError.hpp>

using namespace std;

using namespace Unicorn::Utils;
using namespace Unicorn::Utils::Text;
using namespace Unicorn::Utils::Posix;

using namespace Unicorn::Aux::X11;

Client::Client(int fd) :
	mRunning(true),
	mClientFd(fd),
	mServerFd()
{
	utf8 x0Path = "/tmp/.X11-unix/X0";

	mServerFd = socket(AF_UNIX, SOCK_STREAM, 0);
	sockaddr_un socketAddr;
	socketAddr.sun_family = AF_UNIX;
	strncpy(socketAddr.sun_path, x0Path.c_str(), sizeof(socketAddr.sun_path)/sizeof(char));

	check(connect(mServerFd, (const sockaddr*)(&socketAddr), sizeof(socketAddr)));

	//fcntl(mClientFd, F_SETFD, O_NONBLOCK);
	//fcntl(mServerFd, F_SETFD, O_NONBLOCK);
	mThread = thread(&Client::HandleThread, this);
}

Client::~Client()
{
	mRunning = false;
	mThread.join();
	close(mClientFd);
	close(mServerFd);
}

namespace
{
	// Reference: https://cgit.freedesktop.org/xorg/proto/xproto/tree/Xproto.h

	// TODO: Commands?

	struct Version
	{
		uint16_t Major;
		uint16_t Minor;
	};

	enum class ByteOrder :
		uint8_t
	{
		BigEndian = 'B',
		LittleEndian = 'l'
	};

	struct ClientSetupHeader
	{
		ByteOrder ByteOrder;
		uint8_t Pad0;
		Version Version;
		uint16_t AuthenticationProtocolLength;
		uint16_t AuthenticationDataLength;
		uint8_t Pad1[2];
	};
	static_assert(sizeof(ClientSetupHeader) == 12, "Wrong Size");

	enum class SetupResult :
		uint8_t
	{
	};

	struct ServerSetupHeader
	{
		SetupResult Result;
		uint8_t ReasonLength;
		Version Version;
		uint16_t ExtraWordCount;
	};
	static_assert(sizeof(ServerSetupHeader) == 8, "Wrong Size");

	struct RequestHeader
	{
		uint8_t MajorOpcode;
		uint8_t Data;
		uint16_t WordCount;
	};
	static_assert(sizeof(RequestHeader) == 4, "Wrong Size");

	enum class ResponseType :
		uint8_t
	{
		Error = 0,
		Reply = 1,
		Event = 35, // Value from XCB source code (not headers), but it's part of the X11 protocol... so... idk.
	};

	struct ResponseHeader
	{
		ResponseType Type;
		uint8_t ErrorCode;
		uint16_t SequencePart;
	};
	static_assert(sizeof(ResponseHeader) == 4, "Wrong Size");

	struct ReplySubheader
	{
		uint32_t WordCount;
		uint8_t Data[24];
	};
	static_assert(sizeof(ReplySubheader) == 28, "Wrong Size");

	struct ErrorSubheader
	{
		uint32_t ResourceId;
		uint16_t MinorOpcode;
		uint8_t MajorOpcode;
		uint8_t Pad[21];
		uint32_t Sequence;
	};
	static_assert(sizeof(ErrorSubheader) == 32, "Wrong Size");

	struct EventSubheader
	{
		uint8_t Pad[28];
		uint32_t Sequence;
	};
	static_assert(sizeof(EventSubheader) == 32, "Wrong Size");

	bool Forward(int from, int to, void *buf, size_t len)
	{
		int errorNumber = 0;

		auto recvLen = check(recv(from, buf, len, MSG_DONTWAIT | MSG_PEEK), errorNumber);

		switch (errorNumber)
		{
			case 0:
				if (recvLen >= len)
				{
					check(recv(from, buf, len, MSG_WAITALL));
					check(send(to, buf, len, MSG_WAITALL));
					return true;
				}
				else
				{
					if (recvLen > 0)
						cout << "Have: " << recvLen << endl;
					return false;
				}
			case EWOULDBLOCK:
				return false;
			default:
				throw PosixError(errorNumber);
		}
	}

	bool Forward(int from, int to, size_t len)
	{
		unique_ptr<char[]> buf = unique_ptr<char[]>(new char[len]);

		return Forward(from, to, buf.get(), len);
	}
}

void Client::HandleThread()
{
	// Reference: https://www.x.org/releases/X11R7.7/doc/xproto/x11protocol.html

	ClientSetupHeader clientSetupHeader;
	ServerSetupHeader serverSetupHeader;

	// TODO: Authentication Info

	// Setup
	cout << "Setup..." << endl;
	while (!Forward(mClientFd, mServerFd, &clientSetupHeader, sizeof(clientSetupHeader)))
		;

	{
		while (!Forward(mServerFd, mClientFd, &serverSetupHeader, sizeof(serverSetupHeader)))
			;

		size_t extraLength = (4*serverSetupHeader.ExtraWordCount);
		unique_ptr<char[]> extra = unique_ptr<char[]>(new char[extraLength]);

		while (!Forward(mServerFd, mClientFd, extra.get(), extraLength))
			;

		cout << "Reason: \"";
		for (size_t i = 0; i < serverSetupHeader.ReasonLength; ++i)
		{
			cout << char(extra[i]);
		}
		cout << "\"" << endl;
	}

	cout << "Running..." << endl;

	while (mRunning)
	{
		// Forward Requests
		{
			RequestHeader header;

			if (Forward(mClientFd, mServerFd, &header, sizeof(header)))
			{
				size_t extraLength = (4*header.WordCount) - sizeof(RequestHeader);
				unique_ptr<char[]> extra = unique_ptr<char[]>(new char[extraLength]);

				while (!Forward(mClientFd, mServerFd, extra.get(), extraLength))
					;

				cout
					<< "Request: ("
					<< "majop=" << int(header.MajorOpcode) << ", "
					<< "wordcount=" << header.WordCount << ", "
					<< "data=" << int(header.Data)
					<< ")" << endl;
			}
		}

		// Forward Responses
		{
			ResponseHeader header;

			if (Forward(mServerFd, mClientFd, &header, sizeof(header)))
			{
				switch (header.Type)
				{
					case ResponseType::Error:
					{
						ErrorSubheader subheader;

						while (!Forward(mServerFd, mClientFd, &subheader, sizeof(subheader)))
							;

						cout
							<< "Error: ("
							<< "error=" << int(header.ErrorCode) << ", "
							<< "resource=" << subheader.ResourceId << ", "
							<< "majop=" << int(subheader.MajorOpcode) << ", "
							<< "minop=" << subheader.MinorOpcode
							<< ")" << endl;
					}
						break;
					case ResponseType::Reply:
					{
						ReplySubheader subheader;

						while (!Forward(mServerFd, mClientFd, &subheader, sizeof(subheader)))
							;

						auto extraLength = (4*subheader.WordCount) - sizeof(ResponseHeader) - sizeof(ReplySubheader);
						unique_ptr<char[]> extra = unique_ptr<char[]>(new char[extraLength]);

						while (!Forward(mServerFd, mClientFd, extra.get(), extraLength))
							;

						cout << "Reply" << endl;
					}
						break;
					case ResponseType::Event:
					{
						EventSubheader subheader;

						while (!Forward(mServerFd, mClientFd, &subheader, sizeof(subheader)))
							;

						cout << "Event" << endl;
					}
						break;
					default:
						throw runtime_error("Unknown Response Type");
				}
			}
		}
	}
}
