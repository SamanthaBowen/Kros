#include "Sampler.hpp"

using namespace std;
using namespace Kros::XrUi::Scenes;

Sampler::Sampler() :
	Sampler(Filter::Linear, MipsFilter::None)
{
}

Sampler::Sampler(Filter filter, enum MipsFilter mipsFilter) :
	MinificationFilter(filter),
	MagnificationFilter(filter),
	MipsFilter(mipsFilter),
	Edges({ TextureEdge::Wrap, TextureEdge::Wrap, TextureEdge::Wrap })
{
}
