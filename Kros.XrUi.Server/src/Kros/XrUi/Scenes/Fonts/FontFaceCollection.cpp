#include "FontFaceCollection.hpp"
#include "detail/FontFaceCollectionImpl.hpp"

#include "detail/FontFaceImpl.hpp"

#include <fstream>

using namespace std;
using namespace Kros::XrUi::Scenes::Fonts;
using namespace Kros::XrUi::Scenes::Fonts::detail;

FontFaceCollectionImpl::FontFaceCollectionImpl(vector<uint8_t> data) :
	Data(move(data)),
	Harfbuzz
	(
		hb_blob_create
		(
			(const char *)(Data.data()), Data.size(),
			hb_memory_mode_t::HB_MEMORY_MODE_READONLY,
			nullptr,
			[](void *){}
		)
	),
	FacesCached(hb_face_count(Harfbuzz))
{
}

FontFaceCollectionImpl::~FontFaceCollectionImpl()
{
	hb_blob_destroy(Harfbuzz);
}

namespace
{
	vector<uint8_t> DataFromFile(const filesystem::path &filePath)
	{
		// TODO: Should throw an exception if file failed to open.

		ifstream in(filePath, ifstream::binary);

		return vector<uint8_t>(istreambuf_iterator<char>(in), istreambuf_iterator<char>());
	}
}

FontFaceCollection::FontFaceCollection(vector<uint8_t> data) :
	mImpl(make_shared<FontFaceCollectionImpl>(move(data)))
{
}

FontFaceCollection::FontFaceCollection(const filesystem::path &filePath) :
	FontFaceCollection(DataFromFile(filePath))
{
}

FontFaceCollection::~FontFaceCollection()
{
}

size_t FontFaceCollection::GetFacesCount() const
{
	return hb_face_count(mImpl->Harfbuzz);
}

FontFace FontFaceCollection::GetFace(size_t index) const
{
	if (auto face = mImpl->FacesCached.at(index).lock())
		return FontFace(face);
	else
	{
		face = make_shared<FontFaceImpl>(mImpl, index);
		mImpl->FacesCached.at(index) = face;
		return face;
	}
}

optional<FontFace> FontFaceCollection::TryGetFace(const Aux::Fonts::FontFaceDescription &description) const
{
	for (size_t index = 0; index < GetFacesCount(); ++index)
	{
		const auto &face = GetFace(index);

		if (face.GetDescription() == description)
			return face;
	}

	return nullopt;
}
