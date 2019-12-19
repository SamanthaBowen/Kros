#ifndef Xr_Event_hpp
#define Xr_Event_hpp

#include <memory>
#include <openxr/openxr.h>

namespace Xr
{
	class Instance;
	
	class Event
	{
		friend Instance;
		
		public:
			constexpr Event();
			Event(const XrEventDataBuffer &internal);
			
			operator const XrEventDataBuffer &() const;
			operator const XrEventDataBaseHeader &() const;
			
			constexpr XrStructureType GetType() const;
			constexpr const void *GetNext() const;
		protected:
			XrEventDataBuffer &GetInternal();
			const XrEventDataBuffer &GetInternal() const;
		private:
			mutable std::unique_ptr<XrEventDataBuffer> mInternal;
	};
	
	inline constexpr Event::Event()
	{
	}
	
	inline Event::operator const XrEventDataBuffer &() const
	{
		return GetInternal();
	}
	
	inline Event::operator const XrEventDataBaseHeader &() const
	{
		return *reinterpret_cast<const XrEventDataBaseHeader *>(&GetInternal());
	}
	
	inline constexpr XrStructureType Event::GetType() const
	{
		if (mInternal)
			return mInternal->type;
		else
			return XR_TYPE_EVENT_DATA_BUFFER;
	}
	
	inline constexpr const void *Event::GetNext() const
	{
		if (mInternal)
			return mInternal->next;
		else
			return nullptr;
	}
	
	inline XrEventDataBuffer &Event::GetInternal()
	{
		if (!mInternal)
		{
			mInternal = std::make_unique<XrEventDataBuffer>();
			*mInternal = { XR_TYPE_EVENT_DATA_BUFFER, nullptr };
		}
		
		return *mInternal;
	}
	
	inline const XrEventDataBuffer &Event::GetInternal() const
	{
		if (!mInternal)
		{
			mInternal = std::make_unique<XrEventDataBuffer>();
			*mInternal = { XR_TYPE_EVENT_DATA_BUFFER };
		}
		
		return *mInternal;
	}
}

#endif
