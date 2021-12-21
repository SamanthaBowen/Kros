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
	auto read(boost::asio::ssl::stream<BaseStream> &stream, Buffer &&buffer)
	{
		//std::cout << "CUSTOM READ" << std::endl;
		return boost::asio::async_read(stream, std::forward<Buffer>(buffer), boost::asio::use_future).get();
	}
	
	template <typename BaseStream, typename Buffer>
	auto write(boost::asio::ssl::stream<BaseStream> &stream, Buffer &&buffer)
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

// Idea for running a thread for the IO Context, stopping it by stopping the IO Context and joining, and using the make_work_guard came from a Boost example.

struct RemoteSkeletonController::Impl
{
	io_context IoContext;
	decltype(make_work_guard(declval<io_context&>())) IoContextWorkGuard;
	thread IoContextThread;
	atomic_bool IoContextThreadStopping;
	ssl::context SslContext;
	ssl::stream<ip::tcp::socket> Stream;
	Remote::Frame ReadFrame;
	future<size_t> ReadResult;

	Impl(ip::tcp::endpoint serverEndpoint, utf8_view passphrase);
	~Impl();
};

RemoteSkeletonController::Impl::Impl(ip::tcp::endpoint serverEndpoint, utf8_view passphrase) :
	IoContext(),
	IoContextWorkGuard(make_work_guard(IoContext)),
	IoContextThreadStopping(false),
	SslContext(ssl::context::method::tls),
	Stream(ip::tcp::socket(IoContext), SslContext)
{
	IoContextThread =
		thread
		(
			[this]()
			{
				while (!IoContextThreadStopping)
				{
					boost::system::error_code ec;
					IoContext.run(ec);
					cout << "Stopping: " << ec << endl;
				}
			});
	
	SslContext.load_verify_file("tls/Public.crt");

	Stream.next_layer().connect(serverEndpoint);
	Stream.next_layer().set_option(ip::tcp::no_delay(true));
	Stream.handshake(ssl::stream_base::handshake_type::client);

	Write(Stream, passphrase);

	if (ReadString(Stream) != "OK")
		throw runtime_error("Incorrect Remote Passphrase");
}

RemoteSkeletonController::Impl::~Impl()
{
	Write(Stream, false);
	
	IoContextThreadStopping = true;
	IoContext.stop();
	IoContextThread.join();
}

RemoteSkeletonController::RemoteSkeletonController(const RemoteSkeletonAuthority &authority) :
	mImpl(make_unique<Impl>(ip::tcp::endpoint(ip::make_address(authority.Host), 60740), authority.Passphrase))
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
		Write(mImpl->Stream, true);
		
		mImpl->ReadResult =
			async_read
			(
				mImpl->Stream, mutable_buffer(&mImpl->ReadFrame, sizeof(mImpl->ReadFrame)),
				use_future
			);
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
