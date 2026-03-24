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

#include "Synchronization.hpp"

#include "../Libraries.hpp"

using namespace std;
using namespace Kros::Aux::Graphics::OpenGl::detail::Originals;

#define DEFINE_ORIGINAL_GL(name) decltype(gl_core:: name) gl_core::name = GetOriginalGl< std::remove_pointer_t<decltype(gl_core:: name)> >("gl" #name)

// General Synchronization
DEFINE_ORIGINAL_GL(Finish);
DEFINE_ORIGINAL_GL(Flush);

// Sync Objects
DEFINE_ORIGINAL_GL(ClientWaitSync);
DEFINE_ORIGINAL_GL(DeleteSync);
DEFINE_ORIGINAL_GL(FenceSync);
DEFINE_ORIGINAL_GL(GetSynciv);
DEFINE_ORIGINAL_GL(WaitSync);
