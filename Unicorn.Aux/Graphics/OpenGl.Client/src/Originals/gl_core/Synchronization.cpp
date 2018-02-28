#include "Synchronization.hpp"

#include "../Libraries.hpp"

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail::Originals;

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
