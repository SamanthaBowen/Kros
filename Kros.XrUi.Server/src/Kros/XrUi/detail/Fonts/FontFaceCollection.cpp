#include "FontFaceCollection.hpp"
#include "FontFaceCollectionImpl.hpp"

#include <fstream>

using namespace std;
using namespace Unicorn::Aux::Fonts;
using namespace Unicorn::Xr::detail::Fonts;

inline FontFaceCollection::Impl::Impl(std::vector<uint8_t> data) :
	Data(std::move(data)),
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
	FacesCache(hb_face_count(Harfbuzz), nullopt)
{
}

inline FontFaceCollection::Impl::~Impl()
{
	hb_blob_destroy(Harfbuzz);
}

FontFaceCollection::FontFaceCollection(vector<uint8_t> data) :
	mImpl(make_unique<Impl>(move(data)))
{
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
	if (!mImpl->FacesCache[index])
		mImpl->FacesCache[index] = FontFace(*this, index);

	return *(mImpl->FacesCache[index]);
}

optional<FontFace> FontFaceCollection::TryGetFace(const FontFaceDescription &description) const
{
	for (size_t index = 0; index < GetFacesCount(); ++index)
	{
		const auto &face = GetFace(index);

		if (face.GetFontDescription() == description)
			return face;
	}

	return nullopt;
}
