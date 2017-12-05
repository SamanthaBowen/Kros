#include "SyncLayer.hpp"

#include "Originals/gl_core/Synchronization.hpp"

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

void SyncLayer::Finish()
{
	Originals::gl_core::Finish();
}

void SyncLayer::Flush()
{
	Originals::gl_core::Flush();
}

SyncObject SyncLayer::CreateFenceSync(GLenum condition, GLbitfield flags)
{
	return GetSync(Originals::gl_core::FenceSync(condition, flags));
}

void SyncLayer::DeleteSync(SyncObject sync)
{
	Originals::gl_core::DeleteSync(sync.Pointer);
}
