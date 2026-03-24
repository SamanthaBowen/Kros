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

#include "UndoRedoHistory.hpp"

using namespace std;
using namespace Kros::Aux::Editing;

void UndoRedoHistory::Do(unique_ptr<Delta> &&delta)
{
	delta->Apply();
	mUndoStack.push_back(move(delta));
}

void UndoRedoHistory::Undo()
{
	if (mUndoStack.size() > 0)
	{
		auto delta = move(mUndoStack.back());
		mUndoStack.pop_back();

		delta->Unapply();
		mRedoStack.push_back(move(delta));
	}
}

void UndoRedoHistory::Redo()
{
	if (mRedoStack.size() > 0)
	{
		auto delta = move(mRedoStack.back());
		mRedoStack.pop_back();

		delta->Apply();
		mUndoStack.push_back(move(delta));
	}
}

void UndoRedoHistory::Clear()
{
	mUndoStack.clear();
	mRedoStack.clear();
}
