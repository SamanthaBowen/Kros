#include "AtomManager.hpp"

using namespace std;
using namespace Unicorn::Aux::X11;
using namespace Unicorn::Aux::X11::detail;

AtomManager::AtomManager() :
	PrimarySelection(CreateAtom(1, "PRIMARY", AtomPurpose::Selection)),
	SecondarySelection(CreateAtom(2, "SECONDARY", AtomPurpose::Selection)),
	ArcType(CreateAtom(3, "ARC", AtomPurpose::PropertyType)),
	AtomType(CreateAtom(4, "ATOM", AtomPurpose::PropertyType)),
	BitmapType(CreateAtom(5, "BITMAP", AtomPurpose::PropertyType)),
	CardinalType(CreateAtom(6, "CARDINAL", AtomPurpose::PropertyType)),
	ColormapType(CreateAtom(7, "COLORMAP", AtomPurpose::PropertyType)),
	CursorType(CreateAtom(8, "CURSOR", AtomPurpose::PropertyType)),
	CutBuffer0Property(CreateAtom(9, "CUT_BUFFER0", AtomPurpose::PropertyName)),
	CutBuffer1Property(CreateAtom(10, "CUT_BUFFER1", AtomPurpose::PropertyName)),
	CutBuffer2Property(CreateAtom(11, "CUT_BUFFER2", AtomPurpose::PropertyName)),
	CutBuffer3Property(CreateAtom(12, "CUT_BUFFER3", AtomPurpose::PropertyName)),
	CutBuffer4Property(CreateAtom(13, "CUT_BUFFER4", AtomPurpose::PropertyName)),
	CutBuffer5Property(CreateAtom(14, "CUT_BUFFER5", AtomPurpose::PropertyName)),
	CutBuffer6Property(CreateAtom(15, "CUT_BUFFER6", AtomPurpose::PropertyName)),
	CutBuffer7Property(CreateAtom(16, "CUT_BUFFER7", AtomPurpose::PropertyName))
{
}

Atom *AtomManager::CreateAtom(latin1 name)
{
	return CreateObject(name, AtomPurpose::NotBuiltin);
}

Atom *AtomManager::CreateAtom(uint32_t id, latin1 name, AtomPurpose purpose)
{
	Atom *atom = new Atom(id, name, purpose);
	AddObject(atom);
	return atom;
}
