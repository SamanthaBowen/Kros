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

#ifndef Kros_XrUi_Layer_hpp
#define Kros_XrUi_Layer_hpp

#include <unordered_map>

#include <cupl/registries/registry_set.hpp>

#include "LayerFrame.hpp"
#include "LayerViewImage.hpp"
#include "View.hpp"

namespace Kros::XrUi
{
	class Viewer;

	namespace Layers
	{
		class WrapperLayer;
	}

	namespace Widgets
	{
		class LayerPreview;
	}

	/*!
		\brief Represents a reality, or layer of reality, that can be seen by Viewers.
	*/
	class Layer
	{
		friend XrUi::Viewer;
		friend XrUi::Layers::WrapperLayer;
		friend XrUi::Widgets::LayerPreview;

		protected:
			Layer();

			const cupl::registry_set<Viewer *> &GetViewers();

			virtual void HandleViewerAdded(Viewer *viewer) {};
			virtual void HandleViewerRemoved(Viewer *viewer) {};
			virtual void HandleViewAdded(const View *view) {};
			virtual void HandleViewRemoved(const View *view) {};

			virtual LayerFrame Render(const Viewer *viewer) = 0;

			// TODO: GetLatency? Or time from Render start to Render end?
		private:
			cupl::registry_set<Viewer *> mViewers;
			std::unordered_map<Viewer *, boost::signals2::scoped_connection> mViewRemovedConnections;
			std::unordered_map<Viewer *, boost::signals2::scoped_connection> mViewAddedConnections;

			cupl::registration<Viewer *> RegisterViewer(Viewer *viewer);

			void OnViewerAdded(Viewer *viewer);
			void OnViewerRemoved(Viewer *viewer);
	};
}

#endif
