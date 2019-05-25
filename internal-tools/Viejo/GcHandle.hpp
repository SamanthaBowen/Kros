#ifndef Viejo_GcHandle_hpp
#define Viejo_GcHandle_hpp

#include <mono/metadata/object.h>

namespace Mono
{
	class UnhandledObject;
	
	class GcHandle
	{
		public:
			GcHandle(const GcHandle& other);
			GcHandle(GcHandle&& other);
			
			constexpr GcHandle(std::nullptr_t obj);
			GcHandle(UnhandledObject obj, bool pinned);
			
			~GcHandle();
			
			constexpr bool operator ==(std::nullptr_t rhs) const;
			constexpr bool operator !=(std::nullptr_t rhs) const;
			// TODO: == and != for other GcHandles.
			
			constexpr GcHandle& operator =(const GcHandle& rhs);
			GcHandle& operator =(GcHandle&& rhs);
			
			uint32_t GetInternal() const;
			UnhandledObject Get() const;
		private:
			// `GCHandle.FromIntPtr` implies that 0 is always an invalid GC Handle.
			uint32_t mInternal;
	};
}

#include "UnhandledObject.hpp"

namespace Mono
{
	inline GcHandle::GcHandle(const GcHandle& other) :
		mInternal(other.mInternal)
	{
	}
	
	inline GcHandle::GcHandle(GcHandle&& other) :
		mInternal(std::exchange(other.mInternal, 0))
	{
	}
	
	inline constexpr GcHandle::GcHandle(std::nullptr_t obj) :
		mInternal(0) 
	{
	}
	
	inline GcHandle::GcHandle(UnhandledObject obj, bool pinned) :
		mInternal(obj.GetIsNotNull() ? mono_gchandle_new(obj.GetInternal(), pinned) : 0)
	{
	}
	
	inline GcHandle::~GcHandle()
	{
		if (mInternal)
			mono_gchandle_free(mInternal);
	}
	
	inline constexpr bool GcHandle::operator ==(std::nullptr_t rhs) const
	{
		return mInternal == 0;
	}
	
	inline constexpr bool GcHandle::operator !=(std::nullptr_t rhs) const
	{
		return mInternal != 0;
	}
	
	inline constexpr GcHandle& GcHandle::operator =(const GcHandle& rhs)
	{
		mInternal = rhs.mInternal;
		return *this;
	}
	
	inline GcHandle& GcHandle::operator =(GcHandle&& rhs)
	{
		std::swap(mInternal, rhs.mInternal);
		return *this;
	}
	
	inline uint32_t GcHandle::GetInternal() const
	{
		return mInternal;
	}
	
	inline UnhandledObject GcHandle::Get() const
	{
		return mono_gchandle_get_target(mInternal);
	}
}

#endif
