#include "SamplerHandle.hpp"

#include <boost/qvm/vec_access.hpp>
#include <OgreTextureUnitState.h>

using namespace std;
using namespace boost::qvm;
using namespace Kros::XrUi::Scenes;

SamplerHandle::SamplerHandle() :
	SamplerHandle(nullptr)
{
}

SamplerHandle::SamplerHandle(shared_ptr<Ogre::Sampler> ogre) :
	mOgre(move(ogre))
{
}

shared_ptr<Ogre::Sampler> SamplerHandle::GetOgre() const &
{
	return mOgre;
}

shared_ptr<Ogre::Sampler> SamplerHandle::GetOgre() &&
{
	return move(mOgre);
}

namespace
{
	Ogre::FilterOptions ToOgre(Filter value)
	{
		switch (value)
		{
			case Filter::Nearest:
				return Ogre::FilterOptions::FO_POINT;
			case Filter::Linear:
				return Ogre::FilterOptions::FO_LINEAR;
			case Filter::Anisotropic:
				return Ogre::FilterOptions::FO_ANISOTROPIC;
		}
	}

	Ogre::FilterOptions ToOgre(MipsFilter value)
	{
		switch (value)
		{
			case MipsFilter::None:
				return Ogre::FilterOptions::FO_NONE;
			case MipsFilter::Nearest:
				return Ogre::FilterOptions::FO_POINT;
			case MipsFilter::Linear:
				return Ogre::FilterOptions::FO_LINEAR;
		}
	}

	Ogre::TextureAddressingMode ToOgre(TextureEdge value)
	{
		switch (value)
		{
			case TextureEdge::Wrap:
				return Ogre::TextureAddressingMode::TAM_WRAP;
			case TextureEdge::Mirror:
				return Ogre::TextureAddressingMode::TAM_MIRROR;
			case TextureEdge::Clamp:
				return Ogre::TextureAddressingMode::TAM_CLAMP;
		}
	}
}

void SamplerAccess::Set(Sampler value)
{
	auto *ogre = mHandle.GetOgre().get();

	ogre->setFiltering(ToOgre(value.MinificationFilter), ToOgre(value.MagnificationFilter), ToOgre(value.MipsFilter));

	// TODO: Custom Anisotropy Values
	ogre->setAnisotropy(2);

	ogre->setAddressingMode(ToOgre(X(value.Edges)), ToOgre(Y(value.Edges)), ToOgre(Z(value.Edges)));
}
