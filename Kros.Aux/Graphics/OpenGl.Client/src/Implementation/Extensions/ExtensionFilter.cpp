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

#include "ExtensionFilter.hpp"

#include "Extension.hpp"

using namespace std;
using namespace Kros::Aux::Graphics::OpenGl;

ExtensionFilter::ExtensionFilter(bool allowed) :
	mPlatform(ExtensionPlatformFlags::Any),
	mVendor(ExtensionVendorFlags::Any),
	mShortName(nullopt),
	mAllowed(allowed)
{
}

ExtensionFilter::ExtensionFilter(ExtensionPlatformFlags platform, bool allowed) :
	mPlatform(platform),
	mVendor(ExtensionVendorFlags::Any),
	mShortName(nullopt),
	mAllowed(allowed)
{
}

ExtensionFilter::ExtensionFilter(ExtensionPlatform platform, bool allowed) :
	mPlatform(platform),
	mVendor(ExtensionVendorFlags::Any),
	mShortName(nullopt),
	mAllowed(allowed)
{
}

ExtensionFilter::ExtensionFilter(ExtensionVendorFlags vendor, bool allowed) :
	mPlatform(ExtensionPlatformFlags::Any),
	mVendor(vendor),
	mShortName(nullopt),
	mAllowed(allowed)
{
}

ExtensionFilter::ExtensionFilter(ExtensionVendor vendor, bool allowed) :
	mPlatform(ExtensionPlatformFlags::Any),
	mVendor(vendor),
	mShortName(nullopt),
	mAllowed(allowed)
{
}

ExtensionFilter::ExtensionFilter(const ExtensionName &name, bool allowed) :
	mPlatform(name.GetPlatform()),
	mVendor(name.GetVendor()),
	mShortName(name.GetShortName()),
	mAllowed(allowed)
{
}

ExtensionFilter::ExtensionFilter
(
	std::variant<ExtensionPlatformFlags, ExtensionPlatform> platform,
	std::variant<ExtensionVendorFlags, ExtensionVendor> vendor,
	bool allowed
) :
	ExtensionFilter(platform, vendor, nullopt, allowed)
{
}

ExtensionFilter::ExtensionFilter
(
	variant<ExtensionPlatformFlags, ExtensionPlatform> platform,
	variant<ExtensionVendorFlags, ExtensionVendor> vendor,
	optional<std::string> shortName,
	bool allowed
) :
	mPlatform(platform),
	mVendor(vendor),
	mShortName(shortName),
	mAllowed(allowed)
{
}

namespace
{
	ExtensionPlatformFlags GetFlags(ExtensionPlatform platform)
	{
		switch (platform)
		{
			case ExtensionPlatform::Unknown:
				return ExtensionPlatformFlags::Any;
			case ExtensionPlatform::GL:
				return ExtensionPlatformFlags::PlatformGeneric;
			case ExtensionPlatform::GLX:
			case ExtensionPlatform::AGL:
			case ExtensionPlatform::WGL:
				return ExtensionPlatformFlags::PlatformSpecific;
		}
	}

	ExtensionVendorFlags GetFlags(ExtensionVendor vendor)
	{
		switch (vendor)
		{
			case ExtensionVendor::Unknown:
				return ExtensionVendorFlags::Any;
			case ExtensionVendor::ARB:
			case ExtensionVendor::KHR:
			case ExtensionVendor::OES:
			case ExtensionVendor::OML:
				return ExtensionVendorFlags::ArbApproved | ExtensionVendorFlags::VendorGeneric;
			case ExtensionVendor::EXT:
				return ExtensionVendorFlags::VendorGeneric;
			case ExtensionVendor::EXTX:
				return ExtensionVendorFlags::VendorGeneric | ExtensionVendorFlags::Experimental;
			case ExtensionVendor::_3DFX:
			case ExtensionVendor::_3DLABS:
			case ExtensionVendor::AMD:
			case ExtensionVendor::ATI:
			case ExtensionVendor::GREMEDY:
			case ExtensionVendor::I3D:
			case ExtensionVendor::IBM:
			case ExtensionVendor::INGR:
			case ExtensionVendor::INTEL:
			case ExtensionVendor::KTX:
			case ExtensionVendor::MESA:
			case ExtensionVendor::MTX:
			case ExtensionVendor::NV:
			case ExtensionVendor::PGI:
			case ExtensionVendor::S3:
			case ExtensionVendor::SGI:
			case ExtensionVendor::SUN:
				return ExtensionVendorFlags::VendorSpecific;
			case ExtensionVendor::NVX:
			case ExtensionVendor::SGIX:
			case ExtensionVendor::SGIS:
				return ExtensionVendorFlags::VendorSpecific | ExtensionVendorFlags::Experimental;
		}
	}

	template <typename E>
	bool CheckFlags(E filter, E target)
	{
		return (filter & target) == filter;
	}
}

void ExtensionFilter::Apply(const Extension &extension, bool &allowed) const
{
	const auto &extensionName = extension.GetName();

	if (auto platformFlags = get_if<ExtensionPlatformFlags>(&mPlatform))
	{
		if (!CheckFlags(*platformFlags, GetFlags(extensionName.GetPlatform())))
			return;
	}
	else if (get<ExtensionPlatform>(mPlatform) != extensionName.GetPlatform())
		return;

	if (auto vendorFlags = get_if<ExtensionVendorFlags>(&mVendor))
	{
		if (!CheckFlags(*vendorFlags, GetFlags(extensionName.GetVendor())))
			return;
	}
	else if (get<ExtensionVendor>(mVendor) != extensionName.GetVendor())
		return;

	if (mShortName && *mShortName != extensionName.GetShortName())
		return;

	allowed = mAllowed;
}
