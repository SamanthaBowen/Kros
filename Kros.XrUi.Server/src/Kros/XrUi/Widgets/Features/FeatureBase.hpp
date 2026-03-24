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

#ifndef Kros_XrUi_Widgets_Features_FeatureBase_hpp
#define Kros_XrUi_Widgets_Features_FeatureBase_hpp

#include <memory>
#include <Kros/Aux/Editing/UndoRedoHistory.hpp>

#include "Kros/XrUi/Widgets/Widget.hpp"

namespace Kros::XrUi::Widgets::Features
{
	template <typename T>
	class Feature;

	//! \brief Base class of all Features.
	class FeatureBase :
		public Widget
	{
		// TODO: bool property ShareUndoRedoWithSuperfeature;

		template <typename T>
		friend class Features::Feature;

		private:
			std::weak_ptr<FeatureBase> mSuperfeature;
			std::shared_ptr<Aux::Editing::UndoRedoHistory> mUndoRedoHistory;
		protected:
			FeatureBase(const Utils::Text::utf8 &name);
			std::shared_ptr<Aux::Editing::UndoRedoHistory> GetUndoRedoHistory();
	};
}

#endif
