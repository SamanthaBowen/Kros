/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#include "IccProfile.hpp"

#include <fstream>
#include <lcms2.h>

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Utils::Text;

using namespace Kros::Aux::Graphics::Colors;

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

IccProfile::IccProfile(vector<byte> data) :
	mData(move(data))
{
	mLcmsHandle = cmsOpenProfileFromMem(mData.data(), mData.size());

	if (!mLcmsHandle)
		throw runtime_error("Failed to open ICC Color Profile.");
}

IccProfile::IccProfile(const array_view<byte> &data) :
	IccProfile(vector<byte>(data.begin(), data.end()))
{
}

namespace
{
	vector<byte> ReadAllBytes(const filesystem::path &filepath)
	{
		ifstream fs(filepath, ios::binary);

		// TODO: This might not fully compliant with C++ Standard.
		fs.seekg(0, ios_base::end);
		const size_t size = fs.tellg();
		fs.seekg(0, ios_base::beg);

		// TODO: The vector constructor used here zeroes out values, which isn't necessary since we're going fill it.
		vector<byte> data(size);

		fs.read((char *)(data.data()), data.size());

		if (!fs.eof())
			throw logic_error("Internal Kros Error: Either file changed while reading, or seekg was misused.");

		return data;
	}
}

IccProfile::IccProfile(const filesystem::path &filepath) :
	IccProfile(ReadAllBytes(filepath))
{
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
