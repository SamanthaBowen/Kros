#include "Sampler.hpp"

using namespace std;
using namespace Kros::XrUi::Scenes;

Sampler::Sampler() :
	MinificationFilter(Filter::Linear),
	MagnificationFilter(Filter::Linear),
	MipsFilter(MipsFilter::None),
	Edges({ TextureEdge::Wrap, TextureEdge::Wrap, TextureEdge::Wrap })
{
}
