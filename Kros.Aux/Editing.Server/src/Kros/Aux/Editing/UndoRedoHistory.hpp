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

#ifndef Kros_Aux_Editing_UndoRedoHistory_hpp
#define Kros_Aux_Editing_UndoRedoHistory_hpp

#include <vector>

#include "Delta.hpp"

namespace Kros::Aux::Editing
{
	class UndoRedoHistory
	{
		public:
			void Do(std::unique_ptr<Delta> &&delta);
			void Undo();
			void Redo();
			void Clear();
		private:
			// We would use std::stack, except that stacks don't have a .clear().
			std::vector<std::unique_ptr<Delta>> mUndoStack;
			std::vector<std::unique_ptr<Delta>> mRedoStack;
	};
}

#endif
