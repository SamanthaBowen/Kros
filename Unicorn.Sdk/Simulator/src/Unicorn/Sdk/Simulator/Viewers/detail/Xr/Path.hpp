#ifndef Xr_Path_hpp
#define Xr_Path_hpp

#include <openxr/openxr.h>

namespace Xr
{
	class Path
	{
		public:
			static const Path Null;
			
			constexpr Path();
			constexpr Path(XrPath internal);
			
			constexpr operator XrPath() const;
		private:
			XrPath mInternal;
	};
	
	inline constexpr Path::Path() :
		mInternal(XR_NULL_PATH)
	{
	}
	
	inline constexpr Path::Path(XrPath internal) :
		mInternal(internal)
	{
	}
	
	inline constexpr static const Path Null = Path();
	
	inline constexpr Path::operator XrPath() const
	{
		return mInternal;
	}
}

#endif
