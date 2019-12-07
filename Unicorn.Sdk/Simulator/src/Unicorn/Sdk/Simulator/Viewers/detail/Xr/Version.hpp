#ifndef Xr_Version_hpp
#define Xr_Version_hpp

#include <openxr/openxr.h>

namespace Xr
{
	class Version
	{
		public:
			Version() = default;
			constexpr Version(XrVersion internal);
			constexpr Version(uint16_t major, uint16_t minor, uint32_t patch);
			
			constexpr operator XrVersion() const;
			
			constexpr uint16_t GetMajor() const;
			constexpr uint16_t GetMinor() const;
			constexpr uint32_t GetPatch() const;
		private:
			XrVersion mInternal;
	};
	
	inline constexpr Version::Version(XrVersion internal) :
		mInternal(internal)
	{
	}
	
	inline constexpr Version::Version(uint16_t major, uint16_t minor, uint32_t patch) :
		mInternal(XR_MAKE_VERSION(major, minor, patch))
	{
	}
	
	inline constexpr Version::operator XrVersion() const
	{
		return mInternal;
	}
	
	inline constexpr uint16_t Version::GetMajor() const
	{
		return XR_VERSION_MAJOR(mInternal);
	}
	
	inline constexpr uint16_t Version::GetMinor() const
	{
		return XR_VERSION_MINOR(mInternal);
	}
	
	inline constexpr uint32_t Version::GetPatch() const
	{
		return XR_VERSION_PATCH(mInternal);
	}
}

#endif
