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

#ifndef Kros_Aux_X11_Resources_detail_ResourceManager_hpp
#define Kros_Aux_X11_Resources_detail_ResourceManager_hpp

#include "Kros/Aux/X11/detail/ObjectManager.hpp"

#include "../Resource.hpp"
#include "../Colormap.hpp"
#include "../Cursor.hpp"
#include "../Drawable.hpp"
#include "../Font.hpp"
#include "../GraphicsContext.hpp"
#include "../Pixmap.hpp"
#include "../Window.hpp"
#include "../InputOnlyWindow.hpp"
#include "../InputOutputWindow.hpp"

namespace Kros::Aux::X11::detail
{
	class ResourceManager :
		ObjectManager<Resource>
	{
		public:
			ResourceManager(Server *server);

			Resource *GetResource(uint32_t id);
			bool TryGetResource(uint32_t id, Resource *&out);

			Colormap *GetColormap(uint32_t id);
			Colormap *CreateColormap(uint32_t id, Screen *screen, Visual *visual);
			Cursor *GetCursor(uint32_t id);
			Drawable *GetDrawable(uint32_t id);
			Font *GetOrCreateFont(uint32_t id);
			Pixmap *GetPixmap(uint32_t id);
			Window *GetWindow(uint32_t id);
			bool TryGetWindow(uint32_t id, Window *&out);

			GraphicsContext *CreateGraphicsContext
			(
				uint32_t id,
				Drawable *drawable,
				const GraphicsContextOptions &options
			);

			InputOnlyWindow *CreateInputOnlyWindow
			(
				uint32_t id,
				Window *parent,
				Visual *visual,
				Point point,
				Size size,
				const WindowOptions &options
			);

			InputOutputWindow *CreateInputOutputWindow
			(
				uint32_t id,
				InputOutputWindow *parent,
				Visual *visual,
				Point point,
				Size size,
				uint16_t borderThickness,
				uint8_t depth,
				const WindowOptions &options
			);

			InputOutputWindow *CreateRootWindow
			(
				uint32_t id,
				Screen *rootScreen,
				Visual *visual,
				Point point,
				Size size,
				uint16_t borderThickness,
				uint8_t depth,
				const WindowOptions &options
			);
		public: // TODO: private:
			void AddResource(Resource *resource);
		private:
			Server *mServer;
	};
}

#endif
