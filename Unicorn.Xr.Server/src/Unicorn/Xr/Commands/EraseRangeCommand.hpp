#ifndef Unicorn_Xr_Commands_EraseRangeCommand_hpp
#define Unicorn_Xr_Commands_EraseRangeCommand_hpp

#include <memory>

#include <Unicorn/Utils/Text/any_text.hpp>
#include <Unicorn/Utils/Text/any_text_iterator.hpp>

#include <Unicorn/Aux/Commands/Command.hpp>

namespace Unicorn
{
namespace Xr
{
namespace Commands
{
	class EraseRangeCommand :
		public Aux::Commands::Command
	{
		public:
			const any_text_iterator &GetBegin() const;
			const any_text_iterator &GetEnd() const;
		private:
			any_text_iterator mBegin;
			any_text_iterator mEnd;
	};

	inline const any_text_iterator &InsertAtCommand::GetBegin() const
	{
		return mBegin;
	}

	inline const any_text_iterator &InsertAtCommand::GetEnd() const
	{
		return mEnd;
	}
}
}
}

#endif
