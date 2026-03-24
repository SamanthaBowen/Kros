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

#ifndef Kros_XrUi_Viewers_Viewer_hpp
#define Kros_XrUi_Viewers_Viewer_hpp

#include <deque>
#include <unordered_map>
#include <boost/units/systems/si/frequency.hpp>
#include <boost/units/systems/si/time.hpp>
#include <Kros/Utils/opaque_const_collection.hpp>

#include "Entity.hpp"
#include "LayerFrame.hpp"
#include "View.hpp"

namespace Kros::XrUi
{
	class Layer;
	class TextCaret;

	namespace Widgets
	{
		namespace Features
		{
			class TextFeatureBase;

			template <typename Text>
			class TextFeature;
		}
	}

	//! \brief Represents a participant of the user interface environment, capable of viewing Layers.
	class Viewer :
		public Entity
	{
		friend XrUi::View;

		template <typename Text>
		friend class Widgets::Features::TextFeature;

		public:
			Viewer();
			Viewer(const Utils::Text::utf8 &name);

			virtual ~Viewer();

			//! \brief Get the Space analogous to OpenXR's "Stage" reference space type.
			virtual Geometry::Space GetStageSpace() const = 0;

			const std::vector<const View *> &GetViews() const;

			//! \param handler A function object with the signiture `void (const View *)`.
			template <typename Handler>
			boost::signals2::connection AddViewAddedHandler(Handler &&handler);

			//! \param handler A function object with the signiture `void (const View *)`.
			template <typename Handler>
			boost::signals2::connection AddViewRemovedHandler(Handler &&handler);

			//! \brief Render the Layers to this Viewer's render targets.
			virtual void Update() = 0;

			//! \brief Set the absolute orientation such the given absolute position is directly in front of this Viewer.
			void LookAt(const boost::qvm::vec<Geometry::Length, 3> &absoluteTarget);

			boost::units::quantity<boost::units::si::time> GetDurationOfLastFrame() const;

			/*!
				\brief Get the current instantaneous framerate.

				This is either the duration since the last render, or the duration between the last two renders, whichever is greater.
			*/
			boost::units::quantity<boost::units::si::frequency> GetCurrentFramerate() const;

			/*!
				\brief Get the average framerate using a moving average
			*/
			boost::units::quantity<boost::units::si::frequency> GetAverageFramerate() const;

			size_t GetLayersCount() const;
			Utils::opaque_const_collection<std::shared_ptr<Layer>> GetLayers();
			std::optional<size_t> GetLayerIndex(const Layer *layer) const;
			std::optional<size_t> GetLayerIndex(const std::shared_ptr<Layer> &layer) const;
			void AddLayer(std::shared_ptr<Layer> layer);

			//! \brief Insert a Layer into this Viewer's Layer list at the given index.
			void AddLayer(std::shared_ptr<Layer> layer, size_t index);

			void RemoveLayer(Layer *layer);
			void RemoveLayer(const std::shared_ptr<Layer> &layer);
		protected:
			std::unique_ptr<View> AddView(std::optional<Aux::Media::Video::StereoChannel> channel, Geometry::Space space);

			/*!
				\brief Render the Layers.

				\returns A list of LayerFrames, one for each Layer, ordered the same way as this Viewer's Layer list.
			*/
			std::vector<LayerFrame> Render();

			/*!
				\brief Hint to the user interface that a TextCaret should be placed within a Text Feature.

				\param target The given Text Feature.
				\param relativePosition The given position within the Text Feature.
			*/
			virtual std::shared_ptr<TextCaret> ConsiderCaret
			(
				Widgets::Features::TextFeatureBase *target,
				const boost::qvm::vec<Pose::Length, 3> &relativePosition
			) = 0;
		private:
			struct LayerInfo;

			std::vector<const View *> mViews;
			std::unordered_map<Aux::Media::Video::StereoChannel, const View *> mViewsByChannel;
			std::vector<LayerInfo> mLayerInfos;
			std::unordered_map<const Layer *, size_t> mLayerIndexesByLayer;
			std::deque<std::chrono::steady_clock::time_point> mLastFrameTimes;

			boost::signals2::signal<void (const View *)> mViewAdded;
			boost::signals2::signal<void (const View *)> mViewRemoved;

			void RemoveView(View *view);
	};

	template <typename Handler>
	inline boost::signals2::connection Viewer::AddViewAddedHandler(Handler &&handler)
	{
		return mViewAdded.connect(std::forward<Handler>(handler));
	}

	template <typename Handler>
	inline boost::signals2::connection Viewer::AddViewRemovedHandler(Handler &&handler)
	{
		return mViewRemoved.connect(std::forward<Handler>(handler));
	}

	inline std::optional<size_t> Viewer::GetLayerIndex(const std::shared_ptr<Layer> &layer) const
	{
		return GetLayerIndex(layer.get());
	}

	inline void Viewer::RemoveLayer(const std::shared_ptr<Layer> &layer)
	{
		return RemoveLayer(layer.get());
	}
}

#include "Kros/XrUi/TextCaret.hpp"

#endif
