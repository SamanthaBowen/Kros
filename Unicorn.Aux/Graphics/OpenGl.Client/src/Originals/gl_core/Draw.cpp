#include "Draw.hpp"

#include "../Libraries.hpp"

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail::Originals;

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
