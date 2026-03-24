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

#ifndef Kros_Aux_X11_Any_hpp
#define Kros_Aux_X11_Any_hpp

#include <string>
#include <Kros/Utils/unique_any_ptr.hpp>

#include "Point.hpp"
#include "Atoms/Atom.hpp"
// TODO: #include "Resources/Drawable.hpp"
// TODO: #include "Resources/Window.hpp"
// TODO: #include "Shapes/Arc.hpp"
// TODO: #include "Shapes/Rectangle.hpp"
// TODO: Include more.

#include "detail/AnyData.hpp"

namespace Kros::Aux::X11
{
	class Any
	{
		public:
			Any();
			explicit Any(detail::AnyData &&data, Atom *type);

			template <typename T>
			explicit Any(T &&obj, Atom *type);

			// TODO: ARC -> Shapes::Arc
			// TODO: ATOM -> Atom*
			// TODO: BITMAP
			// TODO: CARDINAL -> uint32_t
			// TODO: COLORMAP -> Colormap*
			// TODO: CURSOR -> Cursor*
			// TODO: DRAWABLE -> Drawable*
			// TODO: FONT -> Font*
			// TODO: INTEGER -> int32_t
			// TODO: PIXMAP -> Pixmap*
			// TODO: POINT -> Point
			// TODO: RECTANGLE -> Shapes::Rectangle
			// TODO: RGB_COLOR_MAP
			// TODO: STRING -> std::string
			// TODO: VISUALID -> Visual*
			// TODO: WINDOW -> Window*
			// TODO: WM_HINTS

			Any &assign(detail::AnyData &&data, Atom *type);

			template <typename T>
			Any &assign(T &&obj, Atom *type);

			Atom *GetType() const;
			const detail::AnyData &GetData() const;
		private:
			detail::AnyData mData;
			Atom *mType;
	};

	inline Any::Any() :
		mData(),
		mType(nullptr)
	{
	}

	inline Any::Any(detail::AnyData &&data, Atom *type) :
		mData(std::move(data)),
		mType(type)
	{
	}

	inline Any &Any::assign(detail::AnyData &&data, Atom *type)
	{
		mData = std::move(data);
		mType = type;
		return *this;
	}

	inline Atom *Any::GetType() const
	{
		return mType;
	}

	inline const detail::AnyData &Any::GetData() const
	{
		return mData;
	}
}

#endif
