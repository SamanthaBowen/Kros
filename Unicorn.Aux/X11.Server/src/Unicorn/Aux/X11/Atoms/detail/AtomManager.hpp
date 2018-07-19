#ifndef Unicorn_Aux_X11_Atoms_detail_AtomManager_hpp
#define Unicorn_Aux_X11_Atoms_detail_AtomManager_hpp

#include "Unicorn/Aux/X11/detail/ObjectManager.hpp"

#include "../Atom.hpp"

namespace Unicorn::Aux::X11::detail
{
	class AtomManager :
		ObjectManager<Atom>
	{
		public:
			Atom *const PrimarySelection;
			Atom *const SecondarySelection;

			Atom *const ArcType;
			Atom *const AtomType;
			Atom *const BitmapType;
			Atom *const CardinalType;
			Atom *const ColormapType;
			Atom *const CursorType;

			Atom *const CutBuffer0Property;
			Atom *const CutBuffer1Property;
			Atom *const CutBuffer2Property;
			Atom *const CutBuffer3Property;
			Atom *const CutBuffer4Property;
			Atom *const CutBuffer5Property;
			Atom *const CutBuffer6Property;
			Atom *const CutBuffer7Property;

			// TODO: Finish predefined atoms.

			/*
			Atom *const RgbBestMapProperty;
			Atom *const RgbDefaultMapProperty;
			Atom *const RgbRedMapProperty;
			Atom *const RgbGreenMapProperty;
			Atom *const RgbBlueMapProperty;
			Atom *const RgbGreyMapProperty;
			Atom *const ResourceManagerProperty;
			// TODO: WM_* Properties
			*/

			/*
			Atom *const DrawableType;
			Atom *const FontType;
			Atom *const IntegerType;
			Atom *const PixmapType;
			Atom *const PointType;
			Atom *const RgbColormapType;
			Atom *const RectangleType;
			Atom *const StringType;
			Atom *const VisualIdType;
			Atom *const WindowType;
			// TODO: WM_HINTS, WM_SIZE_HINTS
			*/

			AtomManager();

			Atom *GetAtom(uint32_t id);
			Atom *CreateAtom(latin1 name);
		private:
			Atom *CreateAtom(uint32_t id, latin1 name, AtomPurpose purpose);
	};

	inline Atom *AtomManager::GetAtom(uint32_t id)
	{
		return GetObject(id);
	}
}

#endif
