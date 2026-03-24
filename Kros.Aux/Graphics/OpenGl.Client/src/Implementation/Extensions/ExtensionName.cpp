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

#include "Extension.hpp"

#include <string_view>

using namespace std;
using namespace Kros::Aux::Graphics;
using namespace Kros::Aux::Graphics::OpenGl;

string OpenGl::to_string(ExtensionPlatform obj)
{
	switch (obj)
	{
		case ExtensionPlatform::Unknown:
			return "?";
		case ExtensionPlatform::GL:
			return "GL";
		case ExtensionPlatform::GLX:
			return "GLX";
		case ExtensionPlatform::AGL:
			return "AGL";
		case ExtensionPlatform::WGL:
			return "WGL";
	}
}

string OpenGl::to_string(ExtensionVendor obj)
{
	switch (obj)
	{
		case ExtensionVendor::Unknown:
			return "?";

		// Generic
		case ExtensionVendor::ARB:
			return "ARB";
		case ExtensionVendor::EXT:
			return "EXT";
		case ExtensionVendor::EXTX:
			return "EXTX";
		case ExtensionVendor::KHR:
			return "KHR";
		case ExtensionVendor::OES:
			return "OES";
		case ExtensionVendor::OML:
			return "OML";

		// Vendor
		case ExtensionVendor::_3DFX:
			return "3DFX";
		case ExtensionVendor::_3DLABS:
			return "3DLABS";
		case ExtensionVendor::AMD:
			return "AMD";
		case ExtensionVendor::APPLE:
			return "APPLE";
		case ExtensionVendor::ATI:
			return "ATI";
		case ExtensionVendor::GREMEDY:
			return "GREMEDY";
		case ExtensionVendor::I3D:
			return "I3D";
		case ExtensionVendor::IBM:
			return "IBM";
		case ExtensionVendor::INGR:
			return "INGR";
		case ExtensionVendor::INTEL:
			return "INTEL";
		case ExtensionVendor::KTX:
			return "KTX";
		case ExtensionVendor::MESA:
			return "MESA";
		case ExtensionVendor::MTX:
			return "MTX";
		case ExtensionVendor::NV:
			return "NV";
		case ExtensionVendor::NVX:
			return "NVX";
		case ExtensionVendor::PGI:
			return "PGI";
		case ExtensionVendor::S3:
			return "S3";
		case ExtensionVendor::SGI:
			return "SGI";
		case ExtensionVendor::SGIX:
			return "SGIX";
		case ExtensionVendor::SGIS:
			return "SGIS";
		case ExtensionVendor::SUN:
			return "SUN";
	}
}

ExtensionName::ExtensionName(const ExtensionName &rhs) :
	mPlatform(rhs.mPlatform),
	mVendor(rhs.mVendor),
	mShortName(rhs.mShortName)
{
}

ExtensionName::ExtensionName(ExtensionName &&rhs) :
	mPlatform(rhs.mPlatform),
	mVendor(rhs.mVendor),
	mShortName(move(rhs.mShortName))
{
}

namespace
{
	inline string_view ConsumeToken(string_view &str)
	{
		const auto tokenSize = str.find('_');

		if (tokenSize != string_view::npos)
		{
			const auto token = str.substr(0, tokenSize);

			str = str.substr(tokenSize + 1);
			return token;
		}
		else
			return "";
	}

	ExtensionPlatform PlatformFromString(string_view str)
	{
		if (str == "GL")
			return ExtensionPlatform::GL;
		else if (str == "GLX")
			return ExtensionPlatform::GLX;
		else if (str == "AGL")
			return ExtensionPlatform::AGL;
		else if (str == "WGL")
			return ExtensionPlatform::WGL;
		else
			return ExtensionPlatform::Unknown;
	}

	ExtensionVendor VendorFromString(string_view str)
	{
		if (str == "ARB")
			return ExtensionVendor::ARB;
		else if (str == "EXT")
			return ExtensionVendor::EXT;
		else if (str == "EXTX")
			return ExtensionVendor::EXTX;
		else if (str == "KHR")
			return ExtensionVendor::KHR;
		else if (str == "OES")
			return ExtensionVendor::OES;
		else if (str == "OML")
			return ExtensionVendor::OML;
		else if (str == "3DFX")
			return ExtensionVendor::_3DFX;
		else if (str == "3DLABS")
			return ExtensionVendor::_3DLABS;
		else if (str == "AMD")
			return ExtensionVendor::AMD;
		else if (str == "APPLE")
			return ExtensionVendor::APPLE;
		else if (str == "ATI")
			return ExtensionVendor::ATI;
		else if (str == "GREMEDY")
			return ExtensionVendor::GREMEDY;
		else if (str == "I3D")
			return ExtensionVendor::I3D;
		else if (str == "IBM")
			return ExtensionVendor::IBM;
		else if (str == "INGR")
			return ExtensionVendor::INGR;
		else if (str == "INTEL")
			return ExtensionVendor::INTEL;
		else if (str == "KTX")
			return ExtensionVendor::KTX;
		else if (str == "MESA")
			return ExtensionVendor::MESA;
		else if (str == "MTX")
			return ExtensionVendor::MTX;
		else if (str == "NV")
			return ExtensionVendor::NV;
		else if (str == "NVX")
			return ExtensionVendor::NVX;
		else if (str == "PGI")
			return ExtensionVendor::PGI;
		else if (str == "S3")
			return ExtensionVendor::S3;
		else if (str == "SGI")
			return ExtensionVendor::SGI;
		else if (str == "SGIX")
			return ExtensionVendor::SGIX;
		else if (str == "SGIS")
			return ExtensionVendor::SGIS;
		else if (str == "SUN")
			return ExtensionVendor::SUN;
		else
			return ExtensionVendor::Unknown;
	}
}

ExtensionName::ExtensionName(string fullName)
{
	string_view str0 = fullName;
	const auto prefix0 = ConsumeToken(str0);
	mPlatform = PlatformFromString(prefix0);

	if (mPlatform != ExtensionPlatform::Unknown)
	{
		string_view str1 = str0;
		const auto prefix1 = ConsumeToken(str1);
		mVendor = VendorFromString(prefix1);

		if (mVendor != ExtensionVendor::Unknown)
			mShortName = str1;
		else
			mShortName = str0;
	}
	else
	{
		mVendor = ExtensionVendor::Unknown;
		mShortName = fullName;
	}
}

string ExtensionName::GetFullName() const
{
	if (mPlatform != ExtensionPlatform::Unknown)
	{
		if (mVendor != ExtensionVendor::Unknown)
			return to_string(mPlatform) + "_" + to_string(mVendor) + "_" + GetShortName();
		else
			return to_string(mPlatform) + "_" + GetShortName();
	}
	else
	{
		if (mVendor != ExtensionVendor::Unknown)
			return to_string(mVendor) + "_" + GetShortName();
		else
			return GetShortName();
	}
}
