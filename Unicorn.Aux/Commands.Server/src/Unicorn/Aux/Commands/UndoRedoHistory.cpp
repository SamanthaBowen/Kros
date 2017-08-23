#include <Unicorn/Aux/Commands/UndoRedoHistory.hpp>

using namespace std;
using namespace Unicorn::Aux::Commands;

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
