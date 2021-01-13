#ifndef Kros_XrUi_Commands_InsertCommand_hpp
#define Kros_XrUi_Commands_InsertCommand_hpp

#include <memory>

#include <Kros/Utils/Text/any_text.hpp>
#include <Kros/Utils/Text/any_text_iterator.hpp>

#include <Kros/Aux/Commands/Command.hpp>

namespace Kros::XrUi::Commands
{
	class InsertCommand :
		public Aux::Commands::Command
	{
		public:
			const any_text &GetText() const;
		private:
			any_text mText;
	};

	inline const any_text &InsertCommand::GetText() const
	{
		return mText;
	}
}

#endif
