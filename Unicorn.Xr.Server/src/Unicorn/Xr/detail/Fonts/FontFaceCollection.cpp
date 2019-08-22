#include "FontFaceCollection.hpp"

using namespace std;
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
	)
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

FontFaceCollection::~FontFaceCollection()
{
}

size_t FontFaceCollection::GetFacesCount()
{
	return hb_face_count(mImpl->Harfbuzz);
}
