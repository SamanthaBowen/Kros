#include "gl_compatibility.hpp"

#include "Libraries.hpp"

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail::Originals;

#define DEFINE_ORIGINAL_GL(name) decltype(gl_compatibility:: name) gl_compatibility::name = GetOriginalGl< std::remove_pointer_t<decltype(gl_compatibility:: name)> >("gl" #name)

DEFINE_ORIGINAL_GL(MatrixMode);
DEFINE_ORIGINAL_GL(LoadMatrixd);
