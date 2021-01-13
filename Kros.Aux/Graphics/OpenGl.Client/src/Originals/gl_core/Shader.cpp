#include "Shader.hpp"

#include "../Libraries.hpp"

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail::Originals;

#define DEFINE_ORIGINAL_GL(name) decltype(gl_core:: name) gl_core::name = GetOriginalGl< std::remove_pointer_t<decltype(gl_core:: name)> >("gl" #name)

DEFINE_ORIGINAL_GL(CompileShader);
DEFINE_ORIGINAL_GL(CreateShader);
DEFINE_ORIGINAL_GL(DeleteShader);
DEFINE_ORIGINAL_GL(GetShaderiv);
DEFINE_ORIGINAL_GL(GetShaderSource);
DEFINE_ORIGINAL_GL(ShaderSource);
DEFINE_ORIGINAL_GL(SpecializeShader);
