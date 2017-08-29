#ifndef Unicorn_Xr_Commands_InsertCommand_hpp
#define Unicorn_Xr_Commands_InsertCommand_hpp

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
	class InsertCommand :
		public Aux::Commands::Command
	{
		public:
			const any_text &GetText() const;
		private:
			any_text mText;
	};

	inline const any_text &InsertAtCommand::GetText() const
	{
		return mText;
	}
}
}
}

#endif
