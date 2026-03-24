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

#include "AtomManager.hpp"

using namespace std;
using namespace Kros::Aux::X11;
using namespace Kros::Aux::X11::detail;

AtomManager::AtomManager() :
	ObjectManager(0),
	PrimarySelection	(CreateAtom(1,	"PRIMARY",				AtomPurpose::Selection)),
	SecondarySelection	(CreateAtom(2,	"SECONDARY",			AtomPurpose::Selection)),
	Arc					(CreateAtom(3,	"ARC",					AtomPurpose::PropertyType)),
	Atom				(CreateAtom(4,	"ATOM",					AtomPurpose::PropertyType)),
	Bitmap				(CreateAtom(5,	"BITMAP",				AtomPurpose::PropertyType)),
	Cardinal			(CreateAtom(6,	"CARDINAL",				AtomPurpose::PropertyType)),
	Colormap			(CreateAtom(7,	"COLORMAP",				AtomPurpose::PropertyType)),
	Cursor				(CreateAtom(8,	"CURSOR",				AtomPurpose::PropertyType)),
	CutBuffer0			(CreateAtom(9,	"CUT_BUFFER0",			AtomPurpose::PropertyName)),
	CutBuffer1			(CreateAtom(10,	"CUT_BUFFER1",			AtomPurpose::PropertyName)),
	CutBuffer2			(CreateAtom(11,	"CUT_BUFFER2",			AtomPurpose::PropertyName)),
	CutBuffer3			(CreateAtom(12,	"CUT_BUFFER3",			AtomPurpose::PropertyName)),
	CutBuffer4			(CreateAtom(13,	"CUT_BUFFER4",			AtomPurpose::PropertyName)),
	CutBuffer5			(CreateAtom(14,	"CUT_BUFFER5",			AtomPurpose::PropertyName)),
	CutBuffer6			(CreateAtom(15,	"CUT_BUFFER6",			AtomPurpose::PropertyName)),
	CutBuffer7			(CreateAtom(16,	"CUT_BUFFER7",			AtomPurpose::PropertyName)),
	Drawable			(CreateAtom(17,	"DRAWABLE",				AtomPurpose::PropertyType)),
	Font				(CreateAtom(18,	"FONT",					AtomPurpose::PropertyType)),
	Integer				(CreateAtom(19,	"INTEGER",				AtomPurpose::PropertyType)),
	Pixmap				(CreateAtom(20,	"PIXMAP",				AtomPurpose::PropertyType)),
	Point				(CreateAtom(21,	"POINT",				AtomPurpose::PropertyType)),
	Rectangle			(CreateAtom(22,	"RECTANGLE",			AtomPurpose::PropertyType)),
	ResourceManager		(CreateAtom(23,	"RESOURCE_MANAGER",		AtomPurpose::PropertyName)),
	RgbColormap			(CreateAtom(24,	"RGB_COLOR_MAP",		AtomPurpose::PropertyType)),
	RgbBestMap			(CreateAtom(25,	"RGB_BEST_MAP",			AtomPurpose::PropertyName)),
	RgbBlueMap			(CreateAtom(26,	"RGB_BLUE_MAP",			AtomPurpose::PropertyName)),
	RgbDefaultMap		(CreateAtom(27,	"RGB_DEFAULT_MAP",		AtomPurpose::PropertyName)),
	RgbGrayMap			(CreateAtom(28,	"RGB_GRAY_MAP",			AtomPurpose::PropertyName)),
	RgbGreenMap			(CreateAtom(29,	"RGB_GREEN_MAP",		AtomPurpose::PropertyName)),
	RgbRedMap			(CreateAtom(30,	"RGB_RED_MAP",			AtomPurpose::PropertyName)),
	String				(CreateAtom(31,	"STRING",				AtomPurpose::PropertyType)),
	VisualId			(CreateAtom(32,	"VISUALID",				AtomPurpose::PropertyType)),
	Window				(CreateAtom(33,	"WINDOW",				AtomPurpose::PropertyType)),
	WmCommand			(CreateAtom(34,	"WM_COMMAND",			AtomPurpose::PropertyName)),
	WmHints				(CreateAtom(35,	"WM_HINTS",				AtomPurpose::PropertyName | AtomPurpose::PropertyType)),
	WmClientMachine		(CreateAtom(36,	"WM_CLIENT_MACHINE",	AtomPurpose::PropertyName)),
	WmIconName			(CreateAtom(37,	"WM_ICON_NAME",			AtomPurpose::PropertyName)),
	WmIconSize			(CreateAtom(38,	"WM_ICON_SIZE",			AtomPurpose::PropertyName)),
	WmName				(CreateAtom(39,	"WM_NAME",				AtomPurpose::PropertyName)),
	WmNormalHints		(CreateAtom(40,	"WM_NORMAL_HINTS",		AtomPurpose::PropertyName)),
	WmSizeHints			(CreateAtom(41,	"WM_SIZE_HINTS",		AtomPurpose::PropertyName)),
	WmZoomHints			(CreateAtom(42,	"WM_ZOOM_HINTS",		AtomPurpose::PropertyName))
{
}

Atom *AtomManager::GetAtom(uint32_t id)
{
	class Atom *out;

	if (TryGetAtom(id, out))
		return out;
	else
		throw invalid_argument("Invalid Atom ID");
}

Atom *AtomManager::CreateAtom(uint32_t id, const latin1 &name)
{
	class Atom *out;

	if (TryGetAtom(id, out))
		throw invalid_argument("Atom with that Id already exists.");
	else if (mAtomsByName.count(name))
		throw invalid_argument("Atom with that name already exists.");
	else
		return CreateAtom(id, name, AtomPurpose::NotBuiltin);
}

bool AtomManager::TryGetAtom(uint32_t id, class Atom *&out)
{
	return TryGetObject(id, out);
}

bool AtomManager::TryGetAtom(const latin1 &name, class Atom *&out)
{
	if (mAtomsByName.count(name))
	{
		out = mAtomsByName.at(name);
		return true;
	}
	else
		return false;
}

bool AtomManager::TryGetOrCreateAtom(const latin1 &name, class Atom *&out)
{
	if (mAtomsByName.count(name))
	{
		out = mAtomsByName.at(name);
		return true;
	}
	else
	{
		class Atom *atom = CreateObject(name, AtomPurpose::NotBuiltin);
		mAtomsByName.emplace(name, atom);
		out = atom;
		return true;
	}
}

Atom *AtomManager::CreateAtom(uint32_t id, latin1 name, AtomPurpose purpose)
{
	class Atom *atom = new class Atom(id, name, purpose);
	AddObject(atom);
	mAtomsByName.emplace(name, atom);
	return atom;
}
