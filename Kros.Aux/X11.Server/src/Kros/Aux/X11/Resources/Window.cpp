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

#include "Window.hpp"

#include "Kros/Aux/X11/Server.hpp"

using namespace std;
using namespace Kros::Aux::X11;
using namespace Kros::Aux::X11::detail;

Window::Window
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
) :
	Drawable(id, size, depth),
	mServer(server),
	mClass(class_),
	mScreen(rootScreen),
	mParent(nullptr),
	mVisual(visual),
	mPoint(point),
	mBorderThickness(borderThickness)
{
	SetOptions(options);
	SetRemainingOptions(options);
}

Window::Window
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
) :
	Drawable(id, size, depth),
	mServer(server),
	mClass(class_),
	mScreen(parent->GetScreen()),
	mParent(parent),
	mVisual(visual),
	mPoint(point),
	mBorderThickness(borderThickness),
	mIsMapped(true)
{
	SetOptions(options);
	SetRemainingOptions(options);
}

void Window::SetPoint(Point point)
{
	mPoint = point;
}

void Window::SetBorderThickness(uint16_t borderThickness)
{
	mBorderThickness = borderThickness;
}

void Window::SetOptions(const WindowOptions &options)
{
	if (options.BackgroundPixmap)
	{
		if (options.BackgroundPixmap.has_regular_value())
			mBackgroundPixmap = options.BackgroundPixmap.regular_value();
		else
		{
			switch (options.BackgroundPixmap.alt_value())
			{
				case BackgroundPixmapAlternative::None:
					mBackgroundPixmap = nullptr;
					break;
				case BackgroundPixmapAlternative::ParentRelative:
					mBackgroundPixmap = mParent ? mParent->mBackgroundPixmap : 0;
					break;
			}
		}
	}

	if (options.BackgroundPixel)
		mBackgroundPixel = *(options.BackgroundPixel);

	if (options.BorderPixmap)
	{
		if (options.BorderPixmap.has_regular_value())
			mBackgroundPixmap = options.BorderPixmap.regular_value();
		else
		{
			switch (options.BorderPixmap.alt_value())
			{
				case BorderPixmapAlternative::CopyFromParent:
					mBackgroundPixmap = mParent ? mServer->CopyPixmap(*(mParent->mBackgroundPixmap)) : nullptr;
					break;
			}
		}
	}

	if (options.BorderPixel)
		mBorderPixel = *(options.BorderPixel);
	if (options.ContentGravity)
		mContentGravity = *(options.ContentGravity);
	if (options.WindowGravity)
		mWindowGravity = *(options.WindowGravity);
	if (options.BackingStoreCondition)
		mBackingStoreCondition = *(options.BackingStoreCondition);
	if (options.BackingPlanes)
		mBackingPlanes = *(options.BackingPlanes);
	if (options.BackingPixel)
		mBackingPixel = *(options.BackingPixel);
	if (options.OverrideRedirect)
		mOverrideRedirect = *(options.OverrideRedirect);
	if (options.SavesUnder)
		mSavesUnder = *(options.SavesUnder);
	if (options.EventMask)
		mEventMask = *(options.EventMask);
	if (options.DoNotPropagateMask)
		mDoNotPropagateMask = *(options.DoNotPropagateMask);

	if (options.Colormap)
	{
		if (options.Colormap.has_regular_value())
			mColormap = options.Colormap.regular_value();
		else
		{
			switch (options.Colormap.alt_value())
			{
				case ColormapAlternative::CopyFromParent:
					mColormap = mParent ? mServer->CopyColormap(*(mParent->mColormap)) : nullptr;
					break;
			}
		}
	}

	if (options.Cursor)
		mCursor = *(options.Cursor);
}

void Window::SetRemainingOptions(const WindowOptions &options)
{
	if (!options.BackgroundPixmap)
		mBackgroundPixmap = nullptr;

	// TODO: What's the default?
	if (!options.BackgroundPixel)
		mBackgroundPixel = Pixel(0);

	if (!options.BorderPixmap)
		mBackgroundPixmap = mParent ? mServer->CopyPixmap(*(mParent->mBackgroundPixmap)) : nullptr;

	// TODO: What's the default?
	if (!options.BorderPixel)
		mBorderPixel = Pixel(0);

	if (!options.ContentGravity)
		mContentGravity = Gravity::None;
	if (!options.WindowGravity)
		mWindowGravity = Gravity::NorthWest;
	if (!options.BackingStoreCondition)
		mBackingStoreCondition = BackingStoreCondition::Never;
	if (!options.BackingPlanes)
		mBackingPlanes = PixelMask::All;
	if (!options.BackingPixel)
		mBackingPixel = Pixel(0);
	if (!options.OverrideRedirect)
		mOverrideRedirect = false;
	if (!options.SavesUnder)
		mSavesUnder = false;
	if (!options.EventMask)
		mEventMask = EmptyEventMask;
	if (!options.DoNotPropagateMask)
		mDoNotPropagateMask = EmptyEventMask;
	if (!options.Colormap)
		mColormap = mParent ? mServer->CopyColormap(*(mParent->mColormap)) : nullptr;
	if (!options.Cursor)
		mCursor = nullptr;
}

void Window::SetIsMapped(bool isMapped)
{
	mIsMapped = isMapped;
}

void Window::SetProperty(Atom *name, Any value)
{
	mPropertyValues.insert_or_assign(name, move(value));
}

void Window::DeleteProperty(Atom *name)
{
	mPropertyValues.erase(name);
}
