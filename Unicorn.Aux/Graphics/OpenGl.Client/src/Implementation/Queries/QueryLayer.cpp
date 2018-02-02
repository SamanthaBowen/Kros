#include "QueryLayer.hpp"

#include "Originals/gl_core/Query.hpp"

using namespace std;
using namespace Unicorn::Utils;

using namespace Unicorn::Aux::Graphics::OpenGl;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

void QueryLayer::Create(GLsizei n, GLuint (&out)[])
{
	Originals::gl_core::GenQueries(n, &(out[0]));
}

void QueryLayer::Delete(array_view<GLuint> queries)
{
	Originals::gl_core::DeleteQueries(queries.size(), queries.data());
}
