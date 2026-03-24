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

#ifndef Kros_XrUi_Widgets_Features_ScalarSlider_hpp
#define Kros_XrUi_Widgets_Features_ScalarSlider_hpp

#include <map>
#include <vector>

#include "Kros/XrUi/Widgets/SliderBase.hpp"
#include "WrapperFeature.hpp"

namespace Kros::XrUi::Widgets::Features
{
	// TODO: Allow measurement types.
	//! \brief A slider bar that binds to a single number value, given a minimum and a maximum.
	class ScalarSlider :
		public WrapperFeature<double, SliderBase>
	{
		public:
			ScalarSlider();
			ScalarSlider(const Utils::Text::utf8 &name);
			ScalarSlider(const Utils::Text::utf8 &name, const std::shared_ptr<Sources::Source<double>> &source);

			ScalarSlider
			(
				const Utils::Text::utf8 &name,
				const std::shared_ptr<Sources::Source<double>> &source,
				Styling::DirectionSpec direction
			);

			Styling::DirectionSpec GetSpecifiedDirection() const;
			void SetSpecifiedDirection(Styling::DirectionSpec direction);
			Styling::Direction GetEffectiveDirection() const;
			/* TODO: 
			std::shared_ptr<Sources::Source<Layout::Direction>> GetDirectionSource() const;
			void SetDirectionSource(const std::shared_ptr<Sources::Source<Layout::Direction>> &directionSource);
			*/

			double GetMinimum() const;
			void SetMinimum(double minimum);
			std::shared_ptr<Sources::Source<double>> GetMinimumSource() const;
			void SetMinimumSource(std::shared_ptr<Sources::Source<double>> minimumSource);

			double GetMaximum() const;
			void SetMaximum(double maximum);
			std::shared_ptr<Sources::Source<double>> GetMaximumSource() const;
			void SetMaximumSource(std::shared_ptr<Sources::Source<double>> maximumSource);

			bool GetSnapsToTicks() const;
			void SetSnapsToTicks(bool snapsToTicks);
			std::shared_ptr<Sources::Source<bool>> GetSnapsToTicksSource() const;
			void SetSnapsToTicksSource(const std::shared_ptr<Sources::Source<bool>> &snapsToTicksSource);
		private:
			boost::signals2::connection mInnerTickGrabbedConnection;
			boost::signals2::connection mInnerSegmentGrabbedConnection;

			SliderHandle *mHandle;
			SliderFilling *mFilling;

			// Primary aligned, not directed
			template <typename V, typename E = typename boost::qvm::vec_traits<V>::scalar_type>
			E Pa(const V &vec) const;
			template <typename V, typename E = typename boost::qvm::vec_traits<V>::scalar_type>
			E &Pa(V &vec) const;

			// TODO: void HandleTickPoked(const std::shared_ptr<Widgets::detail::SliderTrackTick> &tick, const std::shared_ptr<Gestures::Poke> &poke);
			// TODO: void HandleSegmentPoked(const std::shared_ptr<Widgets::detail::SliderTrackSegment> &segment, const std::shared_ptr<Gestures::Poke> &poke);
	};
}

#endif
