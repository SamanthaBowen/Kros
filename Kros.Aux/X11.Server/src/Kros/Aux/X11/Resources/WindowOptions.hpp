#ifndef Unicorn_Aux_X11_WindowOptions_hpp
#define Unicorn_Aux_X11_WindowOptions_hpp

#include <optional>

#include "Unicorn/Aux/X11/BackingStoreCondition.hpp"
#include "Unicorn/Aux/X11/EventMask.hpp"
#include "Unicorn/Aux/X11/Gravity.hpp"
#include "Unicorn/Aux/X11/detail/Option.hpp"
#include "Unicorn/Aux/X11/detail/Pixel.hpp"
#include "Unicorn/Aux/X11/detail/PixelMask.hpp"

#include "Colormap.hpp"
#include "Cursor.hpp"
#include "Pixmap.hpp"

namespace Unicorn::Aux::X11
{
	class Server;

	namespace LowProtocol
	{
		class BlobReader;
		class BlobWriter;
	}

	enum class BackgroundPixmapAlternative :
		uint32_t
	{
		None			= 0,
		ParentRelative	= 1,
	};

	enum class BorderPixmapAlternative :
		uint32_t
	{
		CopyFromParent	= 0,
	};

	enum class ColormapAlternative :
		uint32_t
	{
		CopyFromParent	= 0,
	};

	using BackgroundPixmapOption =
		detail::Option<Pixmap*, BackgroundPixmapAlternative>;

	using BorderPixmapOption =
		detail::Option<Pixmap*, BorderPixmapAlternative>;

	using ColormapOption =
		detail::Option<Colormap*, ColormapAlternative>;

	struct WindowOptions
	{
		// TODO: Change to TryRead
		static void Read(Server &server, LowProtocol::BlobReader &reader, WindowOptions &in);

		BackgroundPixmapOption BackgroundPixmap;
		std::optional<detail::Pixel> BackgroundPixel;
		BorderPixmapOption BorderPixmap;
		std::optional<detail::Pixel> BorderPixel;
		std::optional<Gravity> ContentGravity;
		std::optional<Gravity> WindowGravity;
		std::optional<BackingStoreCondition> BackingStoreCondition;
		std::optional<detail::PixelMask> BackingPlanes;
		std::optional<detail::Pixel> BackingPixel;
		std::optional<bool> OverrideRedirect;
		std::optional<bool> SavesUnder;
		std::optional<enum EventMask> EventMask;
		std::optional<enum EventMask> DoNotPropagateMask;
		ColormapOption Colormap;
		std::optional<Cursor*> Cursor;

		void Write(LowProtocol::BlobWriter &writer) const;
	};
}

#endif
