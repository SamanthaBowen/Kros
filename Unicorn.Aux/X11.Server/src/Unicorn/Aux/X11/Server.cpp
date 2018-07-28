#include "Server.hpp"

#include "Client.hpp"

#include "detail/Timestamp.hpp"
#include "detail/VisualGroup.hpp"

#include "LowProtocol/BlobReader.hpp"
#include "LowProtocol/RawRequest.hpp"

#include "Protocol/Requests/16_InternAtom.hpp"
#include "Protocol/Requests/98_QueryExtension.hpp"
#include "Protocol/Requests/UnknownRequest.hpp"

#include "Protocol/RequestHandlers/DispatchingRequestHandler.hpp"
#include "Protocol/UnknownReply.hpp"
#include "Protocol/Errors/UnknownError.hpp"
#include "Protocol/Events/UnknownEvent.hpp"

using namespace std;
using namespace std::chrono;

using namespace Unicorn::Aux::X11;
using namespace Unicorn::Aux::X11::detail;
using namespace Unicorn::Aux::X11::Protocol;
using namespace Unicorn::Aux::X11::LowProtocol;

Server::Server()
{
	mRequestHandler = make_unique<DispatchingRequestHandler>();
	mStartTime = steady_clock::now();
}

Server::~Server()
{
	unordered_set<Client*> clients = mClients;

	for (auto &&client : clients)
		delete client;
}

Client *Server::AddClient(int fd)
{
	Client *client = new Client(this, fd);

	mClients.emplace(client);
	return client;
}

Atom *Server::GetAtom(uint32_t id)
{
	return mAtomManager.GetAtom(id);
}

Visual *Server::GetVisual(uint32_t id)
{
	return mVisualManager.GetVisual(id);
}

namespace
{
	constexpr uint32_t timestampWrap = numeric_limits<uint32_t>::max();
}

steady_clock::time_point Server::Deserialize(const Timestamp &timestamp)
{
	const auto now = steady_clock::now();

	if (timestamp == Timestamp::CurrentTimeOption)
		return now;
	else
	{
		// TODO: Confirm that this math is correct.

		// 0 is a special X11 timestamp value, so we convert from the range of valid values [1, uint32.max] to [0, uint32.max - 1].
		uint32_t timestampValAdjusted = uint32_t(timestamp) - 1;
		uint32_t currentTimeAdjusted = duration_cast<milliseconds>(now - mStartTime).count() % timestampWrap;

		// Taking into account wraparound, is the given timestamp in the half-space before the current time.
		uint32_t timeDelta = currentTimeAdjusted - timestampValAdjusted;
		if (timeDelta < timestampWrap/2)
		{
			// Given timestamp is in the past.
			return now - milliseconds(timeDelta);
		}
		else
		{
			// Given timestamp is in the future.
			timeDelta -= timestampWrap/2;
			return now + milliseconds(timeDelta);
		}

		// Yes, we just basically use an unsigned int as a signed int. Wraparounds for signed ints are UD.
	}
}

Timestamp Server::Serialize(const steady_clock::time_point &timePoint)
{
	// 0 is a special X11 timestamp value, so we wrap within the range of [1, uint32.max].
	uint32_t timestampVal = duration_cast<milliseconds>(timePoint - mStartTime).count() % timestampWrap;
	timestampVal += 1;

	return Timestamp(timestampVal);
}

unique_ptr<Request> Server::Deserialize(const Client &client, const RawRequest &request)
{
	switch (request.MajorOpcode)
	{
		case MajorOpcode::InternAtom:
			return make_unique<InternAtom>(client, request);
		case MajorOpcode::QueryExtension:
			return make_unique<QueryExtension>(client, request);
		default:
			return make_unique<UnknownRequest>(client, request);
	}
}

unique_ptr<Reply> Server::Deserialize(const Client &client, const RawReply &reply)
{
	return make_unique<UnknownReply>(client, reply);
}

unique_ptr<Error> Server::Deserialize(const Client &client, const RawError &error)
{
	return make_unique<UnknownError>(client, error);
}

unique_ptr<Event> Server::Deserialize(const Client &client, const RawEvent &event)
{
	return make_unique<UnknownEvent>(client, event);
}

/*
	X11 Format:
		Window* RootWindow
		Colormap* DefaultColormap
		Pixel WhitePixel
		Pixel BlackPixel
		EventMask(uint32) CurrentInputMasks
		Size SizeInPixels
		uint16 WidthInMillimeters
		uint16 HeightInMillimeters
		uint16 MinInstalledColormaps
		uint16 MaxInstalledColormaps
		Visual* RootVisual
		BackingStoreCondition BackingStore
		bool SaveUnders
		uint8 RootDepth
		uint8 AllowedDepths.length
		list(VisualGroup) AllowedDepths
*/
Screen *Server::ReadTrueScreen(BlobReader &reader)
{
	unique_ptr<Screen> screen(new Screen());

	uint32_t rootWindowId;
	uint32_t defaultColormapId;
	uint32_t currentInputMasks;
	uint16_t heightMm;
	uint16_t widthMm;
	uint32_t rootVisualId;
	uint8_t backingStoreCondition;
	uint8_t rootDepth;
	uint8_t visualGroupsCount;

	reader.Read(rootWindowId);
	reader.Read(defaultColormapId);
	reader.Read(screen->mWhitePixel);
	reader.Read(screen->mBlackPixel);
	reader.Read(currentInputMasks);
	reader.Read(screen->mSizeInPixels);
	reader.Read(heightMm);
	reader.Read(widthMm);
	reader.Read(screen->mMaxInstalledColormapsGuaranteed);
	reader.Read(screen->mMaxInstalledColormapsAbsolute);
	reader.Read(rootVisualId);
	reader.Read(backingStoreCondition);
	reader.Read(screen->mBackingStoreSupport.SaveUnderAvailible);
	reader.Read(rootDepth);
	reader.Read(visualGroupsCount);

	for (uint8_t i = 0; i < visualGroupsCount; ++i)
	{
		auto visualGroup = ReadTrueVisualGroup(reader);
		uint8_t depth = visualGroup->mDepth;

		screen->mVisualGroupsByDepth.emplace(depth, move(visualGroup));
	}

	Visual *rootVisual = GetVisual(rootVisualId);

	// TODO: ResourceManager.CreateWindow
	InputOutputWindow *rootWindow =
		new InputOutputWindow
		(
			rootWindowId,
			nullptr,
			rootVisual,
			Point(0, 0),
			screen->mSizeInPixels,
			0,
			rootDepth
		);

	mResourceManager.AddResource(rootWindow);
	screen->mRootWindow = rootWindow;

	Colormap *defaultColormap = new Colormap(defaultColormapId);

	mResourceManager.AddResource(defaultColormap);
	screen->mDefaultColormap = defaultColormap;

	screen->mCurrentInputMasks = EventMask(currentInputMasks);
	screen->mSizePhysical =
		{
			Screen::Length::from_value(heightMm),
			Screen::Length::from_value(widthMm)
		};

	screen->mBackingStoreSupport.Condition = BackingStoreCondition(backingStoreCondition);

	Screen *screenPtr = screen.get();
	mScreens.push_back(move(screen));

	return screenPtr;
}

/*
	X11 Format:
		uint8 Depth
		byte[1] pad0
		uint16 Visuals.length
		byte[4] pad1
		list(Visual) Visuals
*/
unique_ptr<VisualGroup> Server::ReadTrueVisualGroup(LowProtocol::BlobReader &reader)
{
	unique_ptr<VisualGroup> visualGroup(new VisualGroup());

	uint16_t visualsCount;

	reader.Read(visualGroup->mDepth);
	reader.Read(visualGroup->mPad0);
	reader.Read(visualsCount);
	reader.Read(visualGroup->mPad1);

	visualGroup->mVisuals.reserve(visualsCount);
	for (uint16_t i = 0; i < visualsCount; ++i)
		visualGroup->mVisuals.push_back(ReadTrueVisual(visualGroup->mDepth, reader));

	return visualGroup;
}

/*
	X11 Format:
		Visual* Id
		VisualClass(uint8) VisualClass
		uint8 BitsPerRgbComponent
		uint16 ColormapSize
		PixelMask RedMask
		PixelMask GreenMask
		PixelMask BlueMask
		byte[4] pad
*/
Visual *Server::ReadTrueVisual(uint8_t depth, LowProtocol::BlobReader &reader)
{
	uint32_t id;
	VisualClass class_;
	uint8_t bitsPerRgbComponent;
	uint16_t colormapSize;
	PixelMask redMask;
	PixelMask greenMask;
	PixelMask blueMask;
	uint8_t pad[4];

	reader.Read(id);
	reader.Read((uint8_t&)(class_));
	reader.Read(bitsPerRgbComponent);
	reader.Read(colormapSize);
	reader.Read(redMask);
	reader.Read(greenMask);
	reader.Read(blueMask);
	reader.Read(pad);

	return
		mVisualManager.CreateVisual
		(
			id, class_, depth, bitsPerRgbComponent, colormapSize, redMask, greenMask, blueMask
		);
}
