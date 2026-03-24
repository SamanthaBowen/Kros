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

#include "Draw.hpp"

#include "../Libraries.hpp"

using namespace std;
using namespace Kros::Aux::Graphics::OpenGl::detail::Originals;

#define DEFINE_ORIGINAL_GL(name) decltype(gl_core:: name) gl_core::name = GetOriginalGl< std::remove_pointer_t<decltype(gl_core:: name)> >("gl" #name)

DEFINE_ORIGINAL_GL(DrawArraysInstancedBaseInstance);
DEFINE_ORIGINAL_GL(DrawArraysIndirect);

DEFINE_ORIGINAL_GL(DrawElements);
DEFINE_ORIGINAL_GL(DrawElementsBaseVertex);

DEFINE_ORIGINAL_GL(DrawRangeElements);
DEFINE_ORIGINAL_GL(DrawRangeElementsBaseVertex);

DEFINE_ORIGINAL_GL(MultiDrawArrays);
DEFINE_ORIGINAL_GL(MultiDrawArraysIndirect);
DEFINE_ORIGINAL_GL(MultiDrawArraysIndirectCount);

DEFINE_ORIGINAL_GL(MultiDrawElements);
DEFINE_ORIGINAL_GL(MultiDrawElementsIndirect);
DEFINE_ORIGINAL_GL(MultiDrawElementsIndirectCount);
