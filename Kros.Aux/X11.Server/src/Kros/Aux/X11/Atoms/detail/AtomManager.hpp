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

#ifndef Kros_Aux_X11_Atoms_detail_AtomManager_hpp
#define Kros_Aux_X11_Atoms_detail_AtomManager_hpp

#include <unordered_map>

#include "Kros/Aux/X11/detail/ObjectManager.hpp"

#include "../Atom.hpp"

namespace Kros::Aux::X11::detail
{
	class AtomManager :
		ObjectManager<Atom>
	{
		private:
			/*
				Must be declared before predefined Atoms, so that it can get initialized before Atoms
				get added to it.
			*/
			std::unordered_map<latin1, class Atom*> mAtomsByName;
		public:
			// Selection Atoms
			class Atom *const PrimarySelection;
			class Atom *const SecondarySelection;

			// Normal Property Name and Type Atoms
			class Atom *const Arc;
			class Atom *const Atom;
			class Atom *const Bitmap;
			class Atom *const Cardinal;
			class Atom *const Colormap;
			class Atom *const Cursor;
			class Atom *const CutBuffer0;
			class Atom *const CutBuffer1;
			class Atom *const CutBuffer2;
			class Atom *const CutBuffer3;
			class Atom *const CutBuffer4;
			class Atom *const CutBuffer5;
			class Atom *const CutBuffer6;
			class Atom *const CutBuffer7;
			class Atom *const Drawable;
			class Atom *const Font;
			class Atom *const Integer;
			class Atom *const Pixmap;
			class Atom *const Point;
			class Atom *const Rectangle;
			class Atom *const ResourceManager;
			class Atom *const RgbColormap;
			class Atom *const RgbBestMap;
			class Atom *const RgbBlueMap;
			class Atom *const RgbDefaultMap;
			class Atom *const RgbGrayMap;
			class Atom *const RgbGreenMap;
			class Atom *const RgbRedMap;
			class Atom *const String;
			class Atom *const VisualId;
			class Atom *const Window;

			// 1st Window Manager related Property Name and Type Atoms
			class Atom *const WmCommand;
			class Atom *const WmHints;
			class Atom *const WmClientMachine;
			class Atom *const WmIconName;
			class Atom *const WmIconSize;
			class Atom *const WmName;
			class Atom *const WmNormalHints;
			class Atom *const WmSizeHints;
			class Atom *const WmZoomHints;

			/*
			class Atom *const FontMinSpace;
			class Atom *const FontNormalSpace;
			class Atom *const FontMaxSpace;
			class Atom *const FontEndSpace;
			class Atom *const FontSuperscriptX;
			class Atom *const FontSuperscriptY;
			class Atom *const FontSubscriptX;
			class Atom *const FontSubscriptY;
			class Atom *const FontUnderlinePosition;
			class Atom *const FontUnderlineThickness;
			class Atom *const FontStrikeoutDescent;
			class Atom *const FontStrikeoutAscent;
			*/

			// TODO: Finish predefined atoms.

			/*
			Atom *const FontItalicAngle;
			Atom *const FontXHeight;
			Atom *const FontQuadWidth;
			Atom *const FontWeight;
			Atom *const FontPointSize;
			Atom *const FontResolution;
			Atom *const FontCopyright;
			Atom *const FontNotice;
			Atom *const FontName;
			Atom *const FontFamilyName;
			Atom *const FontFullName;
			Atom *const FontCapHeight;
			*/

			/*
			Atom *const WmClass;
			Atom *const WmTransientFor;
			*/

			AtomManager();

			class Atom *GetAtom(uint32_t id);
			class Atom *CreateAtom(uint32_t id, const latin1 &name);
			bool TryGetAtom(uint32_t id, class Atom *&out);
			bool TryGetAtom(const latin1 &name, class Atom *&out);
			bool TryGetOrCreateAtom(const latin1 &name, class Atom *&out);
		private:
			class Atom *CreateAtom(uint32_t id, latin1 name, AtomPurpose purpose);
	};
}

#endif
