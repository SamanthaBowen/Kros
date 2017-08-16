#ifndef Unicorn_Aux_Commands_UndoRedoHistory_hpp
#define Unicorn_Aux_Commands_UndoRedoHistory_hpp

#include <vector>
#include "Delta.hpp"

namespace Unicorn
{
namespace Aux
{
namespace Commands
{
	class UndoRedoHistory
	{
		public:
			void Do(const Command &command);
			void Undo();
			void Redo();
		private:
			// We would use std::stack, except that stacks don't have a .clear().
			std::vector<std::shared_ptr<Delta>> mUndoStack;
			std::vector<std::shared_ptr<Delta>> mRedoStack;
	};
}
}
}

#endif
