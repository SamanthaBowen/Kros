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

#include "ResourceManager.hpp"

using namespace std;
using namespace Kros::Aux::X11;
using namespace Kros::Aux::X11::detail;

ResourceManager::ResourceManager(Server *server) :
	ObjectManager(3),
	mServer(server)
{
}

Resource *ResourceManager::GetResource(uint32_t id)
{
	Resource *out;

	if (TryGetResource(id, out))
		return out;
	else
		throw invalid_argument("Invalid Resource ID");
}

bool ResourceManager::TryGetResource(uint32_t id, Resource *&out)
{
	return TryGetObject(id, out);
}

void ResourceManager::AddResource(Resource *resource)
{
	AddObject(resource);
}

Colormap *ResourceManager::GetColormap(uint32_t id)
{
	return static_cast<Colormap*>(GetResource(id));
}

Colormap *ResourceManager::CreateColormap
(
	uint32_t id,
	Screen *screen,
	Visual *visual
)
{
	Resource *resource;

	if (TryGetResource(id, resource))
		throw logic_error("Id already taken.");
	else
	{
		Colormap *colormap =
			new Colormap(id, screen, visual);

		AddResource(colormap);
		return colormap;
	}
}

Cursor *ResourceManager::GetCursor(uint32_t id)
{
	return static_cast<Cursor*>(GetResource(id));
}

Drawable *ResourceManager::GetDrawable(uint32_t id)
{
	return static_cast<Drawable*>(GetResource(id));
}

Font *ResourceManager::GetOrCreateFont(uint32_t id)
{
	Resource *resource;

	if (TryGetResource(id, resource))
		return static_cast<Font*>(resource);
	else
	{
		Font *font = new Font(id);
		AddResource(font);
		return font;
	}
}

GraphicsContext *ResourceManager::CreateGraphicsContext
(
	uint32_t id,
	Drawable *drawable,
	const GraphicsContextOptions &options
)
{
	Resource *resource;

	if (TryGetResource(id, resource))
		throw logic_error("Id already taken.");
	else
	{
		GraphicsContext *gc =
			new GraphicsContext(id, drawable, options);

		AddResource(gc);
		return gc;
	}
}

Pixmap *ResourceManager::GetPixmap(uint32_t id)
{
	return static_cast<Pixmap*>(GetResource(id));
}

Window *ResourceManager::GetWindow(uint32_t id)
{
	return static_cast<Window*>(GetResource(id));
}

bool ResourceManager::TryGetWindow(uint32_t id, Window *&out)
{
	Resource *resource;

	if (TryGetResource(id, resource))
		return (out = dynamic_cast<Window*>(resource));
	else
		return false;
}

InputOnlyWindow *ResourceManager::CreateInputOnlyWindow
(
	uint32_t id,
	Window *parent,
	Visual *visual,
	Point point,
	Size size,
	const WindowOptions &options
)
{
	InputOnlyWindow *window = new InputOnlyWindow(mServer, id, parent, visual, point, size, options);

	AddResource(window);
	return window;
}

InputOutputWindow *ResourceManager::CreateInputOutputWindow
(
	uint32_t id,
	InputOutputWindow *parent,
	Visual *visual,
	Point point,
	Size size,
	uint16_t borderThickness,
	uint8_t depth,
	const WindowOptions &options
)
{
	InputOutputWindow *window =
		new InputOutputWindow(mServer, id, parent, visual, point, size, borderThickness, depth, options);

	AddResource(window);
	return window;
}

InputOutputWindow *ResourceManager::CreateRootWindow
(
	uint32_t id,
	Screen *rootScreen,
	Visual *visual,
	Point point,
	Size size,
	uint16_t borderThickness,
	uint8_t depth,
	const WindowOptions &options
)
{
	InputOutputWindow *window =
		new InputOutputWindow(mServer, id, rootScreen, visual, point, size, borderThickness, depth, options);

	AddResource(window);
	return window;
}
