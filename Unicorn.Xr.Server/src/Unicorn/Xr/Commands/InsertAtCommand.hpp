#ifndef Unicorn_Xr_Commands_InsertAtCommand_hpp
#define Unicorn_Xr_Commands_InsertAtCommand_hpp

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
	class InsertAtCommand :
		public Aux::Commands::Command
	{
		public:
			const any_text &GetText() const;
			const any_text_iterator &GetPosition() const;
		private:
			any_text mText;
			any_text_iterator mPosition;
	};

	inline const any_text &InsertAtCommand::GetText() const
	{
		return mText;
	}

	inline const any_text_iterator &InsertAtCommand::GetPosition() const
	{
		return mPosition;
	}
}
}
}

#endif
