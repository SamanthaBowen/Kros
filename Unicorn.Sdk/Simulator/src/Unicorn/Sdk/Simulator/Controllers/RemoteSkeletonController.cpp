#include "RemoteSkeletonController.hpp"

#include <boost/asio.hpp>
#include <boost/asio/ssl.hpp>
#include <Unicorn/InternalTools/RemoteSkeleton/Frame.hpp>
#include "detail/RemoteStream.hpp"

using namespace std;
using namespace boost::asio;
using namespace boost::qvm;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Input;
using namespace Unicorn::Xr::Input::Skeletons;

using namespace Unicorn::Sdk::Simulator::Controllers;
using namespace Unicorn::Sdk::Simulator::Controllers::detail;

namespace Remote = Unicorn::InternalTools::RemoteSkeleton;

struct RemoteSkeletonController::Impl
{
	io_context IoContext;
	ssl::context SslContext;
	ssl::stream<ip::tcp::socket> Stream;

	Impl(ip::tcp::endpoint serverEndpoint, string_view passphrase);
	~Impl();
};

RemoteSkeletonController::Impl::Impl(ip::tcp::endpoint serverEndpoint, string_view passphrase) :
	SslContext(ssl::context::method::tls),
	Stream(ip::tcp::socket(IoContext), SslContext)
{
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
}

RemoteSkeletonController::RemoteSkeletonController(string_view serverAddress, string_view passphrase) :
	mImpl(make_unique<Impl>(ip::tcp::endpoint(ip::make_address(serverAddress), 60740), passphrase))
{
}

RemoteSkeletonController::~RemoteSkeletonController()
{
}

const Skeleton &RemoteSkeletonController::GetSkeleton() const
{
	return mSkeleton;
}

void RemoteSkeletonController::SetOrigin(Space space)
{
	return mSkeleton.GetSpaceOrigin()->Update(space, SpaceRelation::GetIdentity());
}

namespace
{
	void Translate(Space skeletonSpace, const Pose &remote, Site &unicorn)
	{
		unicorn.GetSpaceOrigin()->Update(skeletonSpace, SpaceRelation::GetDynamicRelation(remote));
	}

	void Translate(Space skeletonSpace, const Remote::Thumb &remote, Thumb &unicorn)
	{
		Translate(skeletonSpace, remote.Cmc, unicorn.Cmc);
		Translate(skeletonSpace, remote.Mcp, unicorn.Mcp);
		Translate(skeletonSpace, remote.Ip, unicorn.Ip);
		Translate(skeletonSpace, remote.Tip, unicorn.Tip);
	}

	void Translate(Space skeletonSpace, const Remote::Finger &remote, Finger &unicorn)
	{
		Translate(skeletonSpace, remote.Cmc, unicorn.Cmc);
		Translate(skeletonSpace, remote.Mcp, unicorn.Mcp);
		Translate(skeletonSpace, remote.Pip, unicorn.Pip);
		Translate(skeletonSpace, remote.Dip, unicorn.Dip);
		Translate(skeletonSpace, remote.Tip, unicorn.Tip);
	}

	void Translate(Space skeletonSpace, const Remote::Hand &remote, Hand &unicorn)
	{
		Translate(skeletonSpace, remote.Palm, unicorn.Palm.Center);

		Translate(skeletonSpace, remote.Thumb_, unicorn.Thumb);
		Translate(skeletonSpace, remote.FirstFinger, unicorn.FirstFinger);
		Translate(skeletonSpace, remote.SecondFinger, unicorn.SecondFinger);
		Translate(skeletonSpace, remote.ThirdFinger, unicorn.ThirdFinger);
		Translate(skeletonSpace, remote.ForthFinger, unicorn.ForthFinger);
	}

	void Translate(Space skeletonSpace, const Remote::Arm &remote, Arm &unicorn)
	{
		Translate(skeletonSpace, remote.Elbow, unicorn.Elbow);
		Translate(skeletonSpace, remote.Wrist, unicorn.Wrist);

		Translate(skeletonSpace, remote.Hand_, unicorn.Hand);
	}

	void Clear(Joint &joint)
	{
		joint.GetSpaceOrigin()->UpdateNull();
	}

	void Clear(EndSite &endSite)
	{
		endSite.GetSpaceOrigin()->UpdateNull();
	}

	void Clear(Bone &bone)
	{
		bone.GetMidpointSpaceOrigin()->UpdateNull();
	}

	void Clear(HandSurface &handSurface)
	{
		Clear(handSurface.Center);
	}

	void Clear(Thumb &thumb)
	{
		Clear(thumb.Cmc);
		Clear(thumb.Metacarpal);
		Clear(thumb.Mcp);
		Clear(thumb.ProximalPhalanx);
		Clear(thumb.Ip);
		Clear(thumb.DistalPhalanx);
		Clear(thumb.Tip);
	}

	void Clear(Finger &finger)
	{
		Clear(finger.Cmc);
		Clear(finger.Metacarpal);
		Clear(finger.Mcp);
		Clear(finger.ProximalPhalanx);
		Clear(finger.Pip);
		Clear(finger.IntermediatePhalanx);
		Clear(finger.Dip);
		Clear(finger.DistalPhalanx);
		Clear(finger.Tip);
	}

	void Clear(Hand &hand)
	{
		Clear(hand.Carpus);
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
		Clear(arm.Forearm);
		Clear(arm.Wrist);
		Clear(arm.Hand);
	}

	void Translate(const Remote::Frame &remote, Skeleton &unicorn)
	{
		if (remote.LeftArm.IsValid)
			Translate(unicorn.GetSpace(), remote.LeftArm, unicorn.LeftArm);
		else
			Clear(unicorn.LeftArm);

		if (remote.RightArm.IsValid)
			Translate(unicorn.GetSpace(), remote.RightArm, unicorn.RightArm);
		else
			Clear(unicorn.RightArm);
	}
}

void RemoteSkeletonController::Update()
{
	Remote::Frame frame;

	Write(mImpl->Stream, true);
	mImpl->Stream.read_some(mutable_buffer(&frame, sizeof(frame)));

	Translate(frame, mSkeleton);
}
