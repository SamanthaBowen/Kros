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

#ifndef Kros_TestApps_Cli_TextActivity_TextActivity_hpp
#define Kros_TestApps_Cli_TextActivity_TextActivity_hpp

#include <Kros/Core/Tasks/Activity.hpp>

namespace Kros::TestApps
{
	class TextActivity :
		public virtual Kros::Core::Activity
	{
		public:
			using direct_bases = std::tuple<Kros::Core::Activity>;

			static Kros::Core::Interface interface();
			static Kros::Core::InterfaceDefinition definition();
			static Kros::Core::Symbol symbol();
			static Kros::Core::OpaqueClass symbolic_type();
		
			// TODO: Make these private.
			TextActivity(Kros::Core::OpaqueAccess access);
			void Initialize();
	};
};

#endif
