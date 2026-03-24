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

#include "Server.hpp"

#include "Client.hpp"

#include "detail/Timestamp.hpp"
#include "detail/VisualGroup.hpp"

#include "LowProtocol/BlobReader.hpp"
#include "LowProtocol/RawRequest.hpp"

#include "Protocol/Requests/01_CreateWindow.hpp"
#include "Protocol/Requests/08_MapWindow.hpp"
#include "Protocol/Requests/12_ConfigureWindow.hpp"
#include "Protocol/Requests/16_InternAtom.hpp"
#include "Protocol/Requests/18_ChangeProperty.hpp"
#include "Protocol/Requests/20_GetProperty.hpp"
#include "Protocol/Requests/43_GetInputFocus.hpp"
#include "Protocol/Requests/55_CreateGc.hpp"
#include "Protocol/Requests/78_CreateColormap.hpp"
#include "Protocol/Requests/98_QueryExtension.hpp"
#include "Protocol/Requests/BigRequests/BigReqEnable.hpp"
#include "Protocol/Requests/GenericEvents/GeQueryVersion.hpp"

#include "Protocol/Xkb/Requests/000_UseExtension.hpp"
#include "Protocol/Xkb/Requests/UnknownRequest.hpp"

#include "Protocol/Glx/Requests/007_QueryVersion.hpp"
#include "Protocol/Glx/Requests/014_GetVisualConfigs.hpp"
#include "Protocol/Glx/Requests/019_QueryServerString.hpp"
#include "Protocol/Glx/Requests/021_GetFBConfigs.hpp"
#include "Protocol/Glx/Requests/035_SetClientInfo2ARB.hpp"
#include "Protocol/Glx/Requests/UnknownRequest.hpp"

#include "Protocol/Requests/UnknownRequest.hpp"

#include "Protocol/RequestHandlers/DispatchingRequestHandler.hpp"
#include "Protocol/UnknownReply.hpp"
#include "Protocol/Errors/UnknownError.hpp"
#include "Protocol/Events/UnknownEvent.hpp"

using namespace std;
using namespace std::chrono;

using namespace Kros::Aux::X11;
using namespace Kros::Aux::X11::detail;
using namespace Kros::Aux::X11::Protocol;
using namespace Kros::Aux::X11::LowProtocol;

Server::Server() :
	mResourceManager(this)
{
	mRequestHandler = make_unique<DispatchingRequestHandler>(*this);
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

const ExtensionManager &Server::GetExtensionManager()
{
	return mExtensionManager;
}

bool Server::TryGetExtension(const latin1 &name, Extension *&out)
{
	return mExtensionManager.TryGetExtension(name, out);
}

Screen *Server::GetScreen(uint32_t id)
{
	return mScreens.at(id).get();
}

Atom *Server::GetAtom(uint32_t id)
{
	return mAtomManager.GetAtom(id);
}

Atom *Server::CreateAtom(uint32_t id, const latin1 &name)
{
	return mAtomManager.CreateAtom(id, name);
}

bool Server::TryGetAtom(const latin1 &name, Atom *&out)
{
	return mAtomManager.TryGetAtom(name, out);
}

bool Server::TryGetOrCreateAtom(const latin1 &name, Atom *&out)
{
	return mAtomManager.TryGetOrCreateAtom(name, out);
}

Colormap *Server::GetColormap(uint32_t id)
{
	return mResourceManager.GetColormap(id);
}

Colormap *Server::CreateColormap(uint32_t id, Screen *screen, Visual *visual)
{
	return mResourceManager.CreateColormap(id, screen, visual);
}

Colormap *Server::CopyColormap(const Colormap &copyFrom)
{
	cout << "Warning: Copying Colormaps not yet supported." << endl;
	return nullptr;
}

Cursor *Server::GetCursor(uint32_t id)
{
	return mResourceManager.GetCursor(id);
}

Drawable *Server::GetDrawable(uint32_t id)
{
	return mResourceManager.GetDrawable(id);
}

Font *Server::GetFont(uint32_t id)
{
	return mResourceManager.GetOrCreateFont(id);
}

GraphicsContext *Server::CreateGraphicsContext
(
	uint32_t id, Drawable *drawable, const GraphicsContextOptions &options
)
{
	return mResourceManager.CreateGraphicsContext(id, drawable, options);
}

Pixmap *Server::GetPixmap(uint32_t id)
{
	return mResourceManager.GetPixmap(id);
}

Pixmap *Server::CopyPixmap(const Pixmap &copyFrom)
{
	cout << "Warning: Copying Pixmaps not yet supported." << endl;
	return nullptr;
}

Window *Server::GetWindow(uint32_t id)
{
	Window *window;

	if (mResourceManager.TryGetWindow(id, window))
		return window;
	else
	{
		// TODO: Do not create a unknown window.
		InputOutputWindow *unknownWindow =
			mResourceManager.CreateRootWindow
			(
				id, (Screen*)(nullptr), nullptr,
				Point(), Size(), 0, 0,
				WindowOptions()
			);

		return unknownWindow;
	}
}

Window *Server::CreateWindow
(
	uint32_t id,
	WindowClass class_,
	Window *parent,
	Visual *visual,
	Point point,
	Size size,
	uint16_t borderThickness,
	uint8_t depth,
	const WindowOptions &options
)
{
	// TODO: Checking

	switch (class_)
	{
		case WindowClass::InputOnly:
			return
				mResourceManager.CreateInputOnlyWindow
				(
					id, parent, visual, point, size, options
				);
		case WindowClass::InputOutput:
			return
				mResourceManager.CreateInputOutputWindow
				(
					id, static_cast<InputOutputWindow*>(parent), visual, point, size,
					borderThickness, depth,
					options
				);
		default:
			throw logic_error("Invalid Window Class");
	}
}

Visual *Server::GetVisual(uint32_t id)
{
	return mVisualManager.GetVisual(id);
}

void Server::SetInputFocus(const InputFocusOption &inputFocus)
{
	if (inputFocus.has_regular_value())
		mInputFocus = inputFocus.regular_value();
	else if (inputFocus.has_alt_value())
	{
		switch (inputFocus.alt_value())
		{
			case InputFocusFallback::None:
			case InputFocusFallback::PointerRoot:
			case InputFocusFallback::FollowKeyboard:
				mInputFocus = inputFocus;
				return;
			case InputFocusFallback::Parent:
				throw logic_error("Not Implemented");
		}

		throw logic_error("Not Implemented");
	}
	else
		throw logic_error("Not Implemented");
}

void Server::SetInputFocusFallback(InputFocusFallback inputFocusFallback)
{
	mInputFocusFallback = inputFocusFallback;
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

unique_ptr<Request> Server::Deserialize(Client &client, const RawRequest &request)
{
	// TODO: Deserializer Map

	switch (request.MajorOpcode)
	{
		case MajorOpcode::CreateWindow:
			return make_unique<Protocol::CreateWindow>(client, request);
		case MajorOpcode::MapWindow:
			return make_unique<Protocol::MapWindow>(client, request);
		case MajorOpcode::ConfigureWindow:
			return make_unique<Protocol::ConfigureWindow>(client, request);
		case MajorOpcode::InternAtom:
			return make_unique<Protocol::InternAtom>(client, request);
		case MajorOpcode::ChangeProperty:
			return make_unique<Protocol::ChangeProperty>(client, request);
		case MajorOpcode::GetProperty:
			return make_unique<Protocol::GetProperty>(client, request);
		case MajorOpcode::GetInputFocus:
			return make_unique<Protocol::GetInputFocus>(client, request);
		case MajorOpcode::CreateGC:
			return make_unique<Protocol::CreateGc>(client, request);
		case MajorOpcode::CreateColormap:
			return make_unique<Protocol::CreateColormap>(client, request);
		case MajorOpcode::QueryExtension:
			return make_unique<Protocol::QueryExtension>(client, request);
		default:
			if (mExtensionManager.BigRequests->GetOwns(request.MajorOpcode))
				return make_unique<Protocol::BigReqEnable>(client, request);
			else if (mExtensionManager.GenericEvents->GetOwns(request.MajorOpcode))
				return make_unique<Protocol::GeQueryVersion>(client, request);
			else if (mExtensionManager.Keyboard->GetOwns(request.MajorOpcode))
			{
				switch (Protocol::Xkb::Request::GetMinorOpcode(request))
				{
					case Xkb::MinorOpcode::UseExtension:
						return make_unique<Protocol::Xkb::UseExtension>(client, request);
					default:
						return make_unique<Protocol::Xkb::UnknownRequest>(client, request);
				}
			}
			else if (mExtensionManager.Glx->GetOwns(request.MajorOpcode))
			{
				switch (Protocol::Glx::Request::GetMinorOpcode(request))
				{
					case Glx::MinorOpcode::QueryVersion:
						return make_unique<Protocol::Glx::QueryVersion>(client, request);
					case Glx::MinorOpcode::GetVisualConfigs:
						return make_unique<Protocol::Glx::GetVisualConfigs>(client, request);
					case Glx::MinorOpcode::QueryServerString:
						return make_unique<Protocol::Glx::QueryServerString>(client, request);
					case Glx::MinorOpcode::GetFBConfigs:
						return make_unique<Protocol::Glx::GetFBConfigs>(client, request);
					case Glx::MinorOpcode::SetClientInfo2ARB:
						return make_unique<Protocol::Glx::SetClientInfo2ARB>(client, request);
					default:
						return make_unique<Protocol::Glx::UnknownRequest>(client, request);
				}
			}
			else
				return make_unique<Protocol::UnknownRequest>(client, request);
	}
}

unique_ptr<Response> Server::Deserialize(Client &client, const RawResponsePtr &response)
{
	if (auto reply = get_if<unique_ptr<RawReply>>(&response))
		return Deserialize(client, **reply);
	else if (auto error = get_if<unique_ptr<RawError>>(&response))
		return Deserialize(client, **error);
	else if (auto event = get_if<unique_ptr<RawEvent>>(&response))
		return Deserialize(client, **event);
	else
		throw logic_error("Internal Kros Error");
}

unique_ptr<Response> Server::Deserialize
(
	Client &client, const RawResponsePtr &response,
	MajorOpcode requestMajorOpcode, uint8_t requestMinorOpcode
)
{
	if (auto reply = get_if<unique_ptr<RawReply>>(&response))
		return Deserialize(client, **reply, requestMajorOpcode, requestMinorOpcode);
	else if (auto error = get_if<unique_ptr<RawError>>(&response))
		return Deserialize(client, **error);
	else if (auto event = get_if<unique_ptr<RawEvent>>(&response))
		return Deserialize(client, **event);
	else
		throw logic_error("Internal Kros Error");
}

unique_ptr<Reply> Server::Deserialize(Client &client, const RawReply &reply)
{
	return make_unique<UnknownReply>(client, reply);
}

unique_ptr<Reply> Server::Deserialize
(
	Client &client, const RawReply &reply,
	MajorOpcode requestMajorOpcode, uint8_t requestMinorOpcode
)
{
	// TODO: Deserializer Map

	switch (requestMajorOpcode)
	{
		case MajorOpcode::InternAtom:
			return make_unique<InternAtom::Reply>(client, reply);
		case MajorOpcode::GetProperty:
			return make_unique<GetProperty::Reply>(client, reply);
		case MajorOpcode::GetInputFocus:
			return make_unique<GetInputFocus::Reply>(client, reply);
		case MajorOpcode::QueryExtension:
			return make_unique<QueryExtension::Reply>(client, reply);
		default:
			if (mExtensionManager.BigRequests->GetOwns(requestMajorOpcode))
				return make_unique<BigReqEnable::Reply>(client, reply);
			else if (mExtensionManager.GenericEvents->GetOwns(requestMajorOpcode))
				return make_unique<GeQueryVersion::Reply>(client, reply);
			else if (mExtensionManager.Keyboard->GetOwns(requestMajorOpcode))
			{
				switch (Xkb::MinorOpcode(requestMinorOpcode))
				{
					case Xkb::MinorOpcode::UseExtension:
						return make_unique<Xkb::UseExtension::Reply>(client, reply);
					default:
						break;
				}
			}
			else if (mExtensionManager.Glx->GetOwns(requestMajorOpcode))
			{
				switch (Glx::MinorOpcode(requestMinorOpcode))
				{
					case Glx::MinorOpcode::QueryVersion:
						return make_unique<Glx::QueryVersion::Reply>(client, reply);
					case Glx::MinorOpcode::GetVisualConfigs:
						return make_unique<Glx::GetVisualConfigs::Reply>(client, reply);
					case Glx::MinorOpcode::QueryServerString:
						return make_unique<Glx::QueryServerString::Reply>(client, reply);
					case Glx::MinorOpcode::GetFBConfigs:
						return make_unique<Glx::GetFBConfigs::Reply>(client, reply);
					default:
						break;
				}
			}
			break;
	}

	return make_unique<UnknownReply>(client, reply);
}

unique_ptr<Error> Server::Deserialize(Client &client, const RawError &error)
{
	return make_unique<UnknownError>(client, error);
}

unique_ptr<Event> Server::Deserialize(Client &client, const RawEvent &event)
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
	const uint32_t screenId = mScreens.size();

	unique_ptr<Screen> screen(new Screen(this, screenId));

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

	InputOutputWindow *rootWindow =
		mResourceManager.CreateRootWindow
		(
			rootWindowId,
			screen.get(),
			rootVisual,
			Point(0, 0),
			screen->mSizeInPixels,
			0,
			rootDepth,
			WindowOptions() // TODO: What are the Root Window Attributes?
		);

	screen->mRootWindow = rootWindow;

	Colormap *defaultColormap = mResourceManager.CreateColormap(defaultColormapId, screen.get(), rootVisual);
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
		byte[4] unused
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
	Blob<4> unused;

	reader.Read(id);
	reader.Read((uint8_t&)(class_));
	reader.Read(bitsPerRgbComponent);
	reader.Read(colormapSize);
	reader.Read(redMask);
	reader.Read(greenMask);
	reader.Read(blueMask);
	reader.Read(unused);

	return
		mVisualManager.CreateVisual
		(
			id, class_, depth, bitsPerRgbComponent, colormapSize,
			redMask, greenMask, blueMask,
			move(unused)
		);
}
