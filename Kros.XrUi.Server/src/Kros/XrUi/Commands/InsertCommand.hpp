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
