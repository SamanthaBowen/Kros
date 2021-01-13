#include "IccProfile.hpp"

#include <lcms2.h>

using namespace std;
using namespace Unicorn::Utils;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Aux::Graphics::Colors;

namespace
{
	class Mlu
	{
		private:
			cmsMLU *mImpl;
			bool mOwnsImpl;
		public:
			Mlu(const cmsMLU *impl) :
				mImpl(cmsMLUdup(impl)),
				mOwnsImpl(true)
			{
			}

			Mlu(const Mlu &obj) :
				mImpl(obj.mOwnsImpl ? cmsMLUdup(obj.mImpl) : obj.mImpl),
				mOwnsImpl(obj.mOwnsImpl)
			{
			}

			Mlu(Mlu &&obj) :
				mImpl(exchange(obj.mImpl, nullptr)),
				mOwnsImpl(exchange(obj.mOwnsImpl, false))
			{
			}

			~Mlu()
			{
				if (mOwnsImpl)
					cmsMLUfree(mImpl);
			}

			utf32 Get(const char language[3], const char country[3])
			{
				auto length = cmsMLUgetWide(mImpl, language, country, nullptr, 0);

				unique_ptr<char32_t[]> buffer(new char32_t[length]);

				// HACK: This is a gamble as to whether lcms's wchar_t is 32-bit.
				cmsMLUgetWide(mImpl, language, country, (wchar_t*)(buffer.get()), length);

				// Add backup null terminator.
				buffer[length - 1] = U'\0';

				return utf32(buffer.get());
			}

			utf32 Get(const char language[3])
			{
				return Get(language, cmsNoCountry);
			}
	};
}

IccProfile IccProfile::sProfileXYZ(cmsCreateXYZProfile());

shared_ptr<const IccProfile> IccProfile::GetSrgbProfile()
{
	static shared_ptr<IccProfile> sProfileSrgb =
		shared_ptr<IccProfile>(new IccProfile(cmsCreate_sRGBProfile()));

	return sProfileSrgb;
}

IccProfile::IccProfile(const utf8 &filepath)
{
	mLcmsHandle = cmsOpenProfileFromFile(filepath.c_str(), "r");

	if (!mLcmsHandle)
		throw runtime_error("Failed to open ICC Color Profile.");
}

IccProfile::IccProfile(const array_view<byte> &data)
{
	mLcmsHandle = cmsOpenProfileFromMem(data.data(), data.size());

	if (!mLcmsHandle)
		throw runtime_error("Failed to open ICC Color Profile.");
}

IccProfile::IccProfile(void *lcmsHandle) :
	mLcmsHandle(lcmsHandle)
{
}

IccProfile::~IccProfile()
{
	if (mLcmsHandle)
		cmsCloseProfile(mLcmsHandle);
}

utf8 IccProfile::GetEnglishName() const
{
	if (cmsIsTag(mLcmsHandle, cmsSigProfileDescriptionTag))
	{
		const cmsMLU *mlu =
			reinterpret_cast<const cmsMLU *>(cmsReadTag(mLcmsHandle, cmsSigProfileDescriptionTag));

		return Mlu(mlu).Get("en");
	}
	else
		return "unnamed ICC Profile";
}
