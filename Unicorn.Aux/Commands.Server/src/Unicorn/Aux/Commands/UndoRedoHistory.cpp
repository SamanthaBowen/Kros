#include <Unicorn/Aux/Commands/UndoRedoHistory.hpp>

using namespace std;
using namespace Unicorn::Aux::Commands;

void UndoRedoHistory::Do(const Command &command)
{
	mRedoStack.clear();
	auto delta = command.Execute();

	if (delta->GetReverse())
		mUndoStack.push_back(delta);
	else
		mUndoStack.clear();
}

void UndoRedoHistory::Undo()
{
	if (mUndoStack.size() > 0)
	{
		auto delta = mUndoStack.back();
		mUndoStack.pop_back();

		delta->GetReverse()->Execute();
		mRedoStack.push_back(delta);
	}
}

void UndoRedoHistory::Redo()
{
	if (mRedoStack.size() > 0)
	{
		auto delta = mRedoStack.back();
		mRedoStack.pop_back();

		delta->GetForward()->Execute();
		mUndoStack.push_back(delta);
	}
}
