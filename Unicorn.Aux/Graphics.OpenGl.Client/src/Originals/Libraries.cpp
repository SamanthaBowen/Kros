#include "Libraries.hpp"

// Remember that these can be set to RTLD_NEXT.

void *const Unicorn::Aux::Graphics::OpenGl::detail::Originals::GlLibrary = dlopen("/usr/lib/libGL.so", RTLD_LAZY);
void *const Unicorn::Aux::Graphics::OpenGl::detail::Originals::GlxLibrary = dlopen("/usr/lib/libGLX.so", RTLD_LAZY);
