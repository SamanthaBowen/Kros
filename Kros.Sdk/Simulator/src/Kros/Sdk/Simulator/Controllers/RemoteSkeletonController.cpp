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

#include "RemoteSkeletonController.hpp"

#include <chrono>
#include <future>
#include <boost/asio.hpp>
#include <boost/asio/ssl.hpp>
#include <Kros/Utils/Math/Constants.hpp>
#include <Kros/InternalTools/RemoteSkeleton/Frame.hpp>
#include <Kros/XrUi/Reference/MeasurementUnits.hpp>

#include <iostream>

namespace
{
	template <typename BaseStream, typename Buffer>
	auto read(boost::asio::ssl::stream<BaseStream>& stream, Buffer&& buffer)
	{
		//std::cout << "CUSTOM READ" << std::endl;
		return boost::asio::async_read(stream, std::forward<Buffer>(buffer), boost::asio::use_future).get();
	}
	
	template <typename BaseStream, typename Buffer>
	auto write(boost::asio::ssl::stream<BaseStream>& stream, Buffer&& buffer)
	{
		//std::cout << "CUSTOM WRITE" << std::endl;
		return boost::asio::async_write(stream, std::forward<Buffer>(buffer), boost::asio::use_future).get();
	}
}

#include "detail/RemoteStream.hpp"

using namespace std;
using namespace std::chrono;
using namespace boost::asio;
using namespace boost::qvm;
using namespace Kros::Utils::Math;
using namespace Kros::Utils::Text;

using namespace Kros::XrUi;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Input;
using namespace Kros::XrUi::Input::Skeletons;
using namespace Kros::XrUi::Reference;

using namespace Kros::Sdk::Simulator::Controllers;
using namespace Kros::Sdk::Simulator::Controllers::detail;

namespace Remote = Kros::InternalTools::RemoteSkeleton;

namespace
{
	ip::tcp::socket& GetTcpSocket(ip::tcp::socket& tcpSocket)
	{
		return tcpSocket;
	}

	ip::tcp::socket& GetTcpSocket(ssl::stream<ip::tcp::socket>& sslStream)
	{
		return sslStream.next_layer();
	}

	void SecureHandshake(ip::tcp::socket& tcpSocket)
	{
	}

	void SecureHandshake(ssl::stream<ip::tcp::socket>& sslStream)
	{
		sslStream.handshake(ssl::stream_base::handshake_type::client);
	}
}

// Idea for running a thread for the IO Context, stopping it by stopping the IO Context and joining, and using the make_work_guard came from a Boost example.

class RemoteSkeletonController::Impl
{
	private:
		io_context mIoContext;
		decltype(make_work_guard(declval<io_context&>())) mIoContextWorkGuard;
		atomic_bool mIoContextThreadStopping;
		thread mIoContextThread;
		std::optional<ssl::context> mSslContext;
		std::variant<ip::tcp::socket, ssl::stream<ip::tcp::socket>> mStream;
	public:
		Remote::Frame ReadFrame;
		future<size_t> ReadResult;

		Impl(ip::tcp::endpoint serverEndpoint, utf8_view passphrase, bool useTls);
		~Impl();

		string ReadString();
		void BeginReadFrame();

		void Write(bool value);
		void Write(string_view value);
};

RemoteSkeletonController::Impl::Impl(ip::tcp::endpoint serverEndpoint, utf8_view passphrase, bool useTls) :
	mIoContext(),
	mIoContextWorkGuard(make_work_guard(mIoContext)),
	mIoContextThreadStopping(false),
	mStream(in_place_type<ip::tcp::socket>, mIoContext)
{
	if (useTls)
	{
		mSslContext.emplace(ssl::context::method::tls);

		auto tcpSocket = move(get<ip::tcp::socket>(mStream));
		mStream.emplace<ssl::stream<ip::tcp::socket>>(move(tcpSocket), *mSslContext);
	}

	mIoContextThread =
		thread
		(
			[this]()
			{
				while (!mIoContextThreadStopping)
				{
					mIoContext.run();
				}
			});
	
	if (mSslContext)
		mSslContext->load_verify_file("tls/Public.crt");

	ip::tcp::socket& tcpSocket = visit([](auto& stream) -> ip::tcp::socket& { return GetTcpSocket(stream); }, mStream);

	tcpSocket.connect(serverEndpoint);
	tcpSocket.set_option(ip::tcp::no_delay(true));
	visit([](auto& stream) { SecureHandshake(stream); }, mStream);

	Write(passphrase);

	if (ReadString() != "OK")
		throw runtime_error("Incorrect Remote Passphrase");
}

RemoteSkeletonController::Impl::~Impl()
{
	Write(false);
	
	mIoContextThreadStopping = true;
	mIoContext.stop();
	mIoContextThread.join();
}

string RemoteSkeletonController::Impl::ReadString()
{
	return visit([](auto& stream) { return detail::ReadString(stream); }, mStream);
}

void RemoteSkeletonController::Impl::BeginReadFrame()
{
	visit
	(
		[this](auto& stream)
		{
			ReadResult =
			async_read
			(
				stream, mutable_buffer(&ReadFrame, sizeof(ReadFrame)),
				use_future
			);
		},
		mStream
	);
}

void RemoteSkeletonController::Impl::Write(bool value)
{
	visit([value](auto& stream) { detail::Write(stream, value); }, mStream);
}

void RemoteSkeletonController::Impl::Write(string_view value)
{
	visit([value](auto& stream) { detail::Write(stream, value); }, mStream);
}

RemoteSkeletonController::RemoteSkeletonController(const RemoteSkeletonAuthority& authority, bool useTls) :
	mImpl(make_unique<Impl>(ip::tcp::endpoint(ip::make_address(string_view(authority.Host)), 60740), authority.Passphrase, useTls))
{
}

RemoteSkeletonController::~RemoteSkeletonController()
{
}

namespace
{
	void Translate(Space skeletonSpace, const Pose &remote, Site &kros)
	{
		kros.GetSpaceOrigin()->Update(skeletonSpace, SpaceRelation::GetDynamicRelation(remote));
	}

	void Translate(Space skeletonSpace, const Remote::Thumb &remote, Thumb &kros)
	{
		Translate(skeletonSpace, remote.Cmc, kros.Cmc);
		Translate(skeletonSpace, remote.Mcp, kros.Mcp);
		Translate(skeletonSpace, remote.Ip, kros.Ip);
		Translate(skeletonSpace, remote.Tip, kros.Tip);
	}

	void Translate(Space skeletonSpace, const Remote::Finger &remote, Finger &kros)
	{
		Translate(skeletonSpace, remote.Cmc, kros.Cmc);
		Translate(skeletonSpace, remote.Mcp, kros.Mcp);
		Translate(skeletonSpace, remote.Pip, kros.Pip);
		Translate(skeletonSpace, remote.Dip, kros.Dip);
		Translate(skeletonSpace, remote.Tip, kros.Tip);
	}

	void Translate(Space skeletonSpace, const Remote::Hand &remote, Hand &kros)
	{
		Translate(skeletonSpace, remote.Palm, kros.Palm.Center);

		Translate(skeletonSpace, remote.Thumb_, kros.Thumb);
		Translate(skeletonSpace, remote.FirstFinger, kros.FirstFinger);
		Translate(skeletonSpace, remote.SecondFinger, kros.SecondFinger);
		Translate(skeletonSpace, remote.ThirdFinger, kros.ThirdFinger);
		Translate(skeletonSpace, remote.ForthFinger, kros.ForthFinger);
	}

	void Translate(Space skeletonSpace, const Remote::Arm &remote, Arm &kros)
	{
		Translate(skeletonSpace, remote.Elbow, kros.Elbow);
		Translate(skeletonSpace, remote.Wrist, kros.Wrist);

		Translate(skeletonSpace, remote.Hand_, kros.Hand);
	}

	void Clear(Joint &joint)
	{
		joint.GetSpaceOrigin()->UpdateNull();
	}

	void Clear(EndSite &endSite)
	{
		endSite.GetSpaceOrigin()->UpdateNull();
	}

	void Clear(HandSurface &handSurface)
	{
		Clear(handSurface.Center);
	}

	void Clear(Thumb &thumb)
	{
		Clear(thumb.Cmc);
		//Clear(thumb.Metacarpal);
		Clear(thumb.Mcp);
		//Clear(thumb.ProximalPhalanx);
		Clear(thumb.Ip);
		//Clear(thumb.DistalPhalanx);
		Clear(thumb.Tip);
	}

	void Clear(Finger &finger)
	{
		Clear(finger.Cmc);
		//Clear(finger.Metacarpal);
		Clear(finger.Mcp);
		//Clear(finger.ProximalPhalanx);
		Clear(finger.Pip);
		//Clear(finger.IntermediatePhalanx);
		Clear(finger.Dip);
		//Clear(finger.DistalPhalanx);
		Clear(finger.Tip);
	}

	void Clear(Hand &hand)
	{
		//Clear(hand.Carpus);
		Clear(hand.Palm);
		Clear(hand.Back);
		Clear(hand.Thumb);
		Clear(hand.FirstFinger);
		Clear(hand.SecondFinger);
		Clear(hand.ThirdFinger);
		Clear(hand.ForthFinger);
	}

	void Clear(Arm &arm)
	{
		Clear(arm.Shoulder);
		Clear(arm.Elbow);
		//Clear(arm.Forearm);
		Clear(arm.Wrist);
		Clear(arm.Hand);
	}

	void Translate(Space skeletonSpace, const Remote::Frame &remote, Skeleton &kros)
	{
		if (remote.LeftArm.IsValid)
			Translate(skeletonSpace, remote.LeftArm, kros.LeftArm);
		else
			Clear(kros.LeftArm);

		if (remote.RightArm.IsValid)
			Translate(skeletonSpace, remote.RightArm, kros.RightArm);
		else
			Clear(kros.RightArm);
	}
}

#include <iostream>

void RemoteSkeletonController::Update()
{
	if (!mImpl->ReadResult.valid())
	{
		mImpl->Write(true);
		mImpl->BeginReadFrame();
	}
	
	if (mImpl->ReadResult.wait_for(duration<double>(1.0/60)) == future_status::ready)
	{
		mImpl->ReadResult.get();
		
		auto &skeleton = GetSkeletonImpl();

		// HACK: Visually line up hand with real life hands in Zed+Leap setup.
		auto space =
			skeleton.GetSpace().OffsetBy
			(
				Pose
				(
					0*cm, -10*cm, -10*cm,
					rotx_quat(-quarter_tau) * roty_quat(half_tau)
				)
			);

		Translate(move(space), mImpl->ReadFrame, GetSkeletonImpl());
	}
}
