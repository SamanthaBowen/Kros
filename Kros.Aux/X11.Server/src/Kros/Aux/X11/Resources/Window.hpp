#ifndef Unicorn_Aux_X11_Window_hpp
#define Unicorn_Aux_X11_Window_hpp

#include <unordered_map>

#include "Unicorn/Aux/X11/Any.hpp"
#include "Unicorn/Aux/X11/BackingStoreCondition.hpp"
#include "Unicorn/Aux/X11/EventMask.hpp"
#include "Unicorn/Aux/X11/Gravity.hpp"
#include "Unicorn/Aux/X11/Point.hpp"
#include "Unicorn/Aux/X11/detail/Pixel.hpp"
#include "Unicorn/Aux/X11/detail/PixelMask.hpp"

#include "Drawable.hpp"

namespace Unicorn::Aux::X11
{
	class Atom;
	class Screen;
	class Server;
	class Visual;

	class Colormap;
	class Cursor;
	class Pixmap;

	struct WindowOptions;

	enum class WindowClass
	{
		InputOutput	= 1,
		InputOnly	= 2,
	};

	class Window :
		public Drawable
	{
		public:
			// TODO: Getters for Parent, Class, Point, BorderThickness
			Screen *GetScreen();
			Visual *GetVisual();
			Point GetPoint() const;
			void SetPoint(Point point);
			void SetPoint(int16_t x, int16_t y);
			void SetX(int16_t x);
			void SetY(int16_t y);

			using Drawable::SetSize;
			using Drawable::SetWidth;
			using Drawable::SetHeight;

			uint16_t GetBorderThickness() const;
			void SetBorderThickness(uint16_t borderThickness);

			void SetOptions(const WindowOptions &options);

			// TODO: Return X11 Result
			void SetIsMapped(bool isMapped);

			// TODO: Return X11 Result
			void SetProperty(Atom *name, Any value);
			void DeleteProperty(Atom *name);
		protected:
			Window
			(
				Server *server,
				uint32_t id,
				WindowClass class_,
				Screen *rootScreen,
				Visual *visual,
				Point point,
				Size size,
				uint16_t borderThickness,
				uint8_t depth,
				const WindowOptions &options
			);

			Window
			(
				Server *server,
				uint32_t id,
				WindowClass class_,
				Window *parent,
				Visual *visual,
				Point point,
				Size size,
				uint16_t borderThickness,
				uint8_t depth,
				const WindowOptions &options
			);
		private:
			Server *mServer;

			// Basic
			WindowClass mClass;
			Screen *mScreen;
			Window *mParent;
			Visual *mVisual;
			Point mPoint;
			uint16_t mBorderThickness;

			// Options/Attributes
			Pixmap *mBackgroundPixmap;
			detail::Pixel mBackgroundPixel;
			Pixmap *mBorderPixmap;
			detail::Pixel mBorderPixel;
			Gravity mContentGravity;
			Gravity mWindowGravity;
			BackingStoreCondition mBackingStoreCondition;
			detail::PixelMask mBackingPlanes;
			detail::Pixel mBackingPixel;
			bool mOverrideRedirect;
			bool mSavesUnder;
			EventMask mEventMask;
			EventMask mDoNotPropagateMask;
			Colormap *mColormap;
			Cursor *mCursor;

			// Misc
			bool mIsMapped;

			// Properties
			std::unordered_map<Atom*, Any> mPropertyValues;

			void SetRemainingOptions(const WindowOptions &options);
	};

	inline Screen *Window::GetScreen()
	{
		return mScreen;
	}

	inline Visual *Window::GetVisual()
	{
		return mVisual;
	}

	inline Point Window::GetPoint() const
	{
		return mPoint;
	}

	inline void Window::SetPoint(int16_t x, int16_t y)
	{
		SetPoint(Point(x, y));
	}

	inline void Window::SetX(int16_t x)
	{
		SetPoint(x, mPoint.Y);
	}

	inline void Window::SetY(int16_t y)
	{
		SetPoint(mPoint.X, y);
	}

	inline uint16_t Window::GetBorderThickness() const
	{
		return mBorderThickness;
	}
}

#include "Unicorn/Aux/X11/Screen.hpp"
#include "Unicorn/Aux/X11/Atoms/Atom.hpp"
#include "WindowOptions.hpp"
#include "Colormap.hpp"
#include "Cursor.hpp"
#include "Pixmap.hpp"

#endif
