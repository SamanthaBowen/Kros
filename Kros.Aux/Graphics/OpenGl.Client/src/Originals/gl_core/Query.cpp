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

#include "Query.hpp"

#include "../Libraries.hpp"

using namespace std;
using namespace Kros::Aux::Graphics::OpenGl::detail::Originals;

#define DEFINE_ORIGINAL_GL(name) decltype(gl_core:: name) gl_core::name = GetOriginalGl< std::remove_pointer_t<decltype(gl_core:: name)> >("gl" #name)

DEFINE_ORIGINAL_GL(BeginConditionalRender);
DEFINE_ORIGINAL_GL(BeginQuery);
DEFINE_ORIGINAL_GL(BeginQueryIndexed);
DEFINE_ORIGINAL_GL(DeleteQueries);
DEFINE_ORIGINAL_GL(EndConditionalRender);
DEFINE_ORIGINAL_GL(EndQuery);
DEFINE_ORIGINAL_GL(EndQueryIndexed);
DEFINE_ORIGINAL_GL(GenQueries);
DEFINE_ORIGINAL_GL(GetQueryiv);
DEFINE_ORIGINAL_GL(GetQueryIndexediv);
DEFINE_ORIGINAL_GL(GetQueryObjectiv);
DEFINE_ORIGINAL_GL(GetQueryObjectuiv);
DEFINE_ORIGINAL_GL(GetQueryObjecti64v);
DEFINE_ORIGINAL_GL(GetQueryObjectui64v);
DEFINE_ORIGINAL_GL(GetQueryBufferObjectiv);
DEFINE_ORIGINAL_GL(GetQueryBufferObjectuiv);
DEFINE_ORIGINAL_GL(GetQueryBufferObjecti64v);
DEFINE_ORIGINAL_GL(GetQueryBufferObjectui64v);
DEFINE_ORIGINAL_GL(IsQuery);
DEFINE_ORIGINAL_GL(QueryCounter);
