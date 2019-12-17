#ifndef Xr_Events_CompositionLayer_hpp
#define Xr_Events_CompositionLayer_hpp

#include <openxr/openxr.h>

namespace Xr
{
	using CompositionLayerFlags = XrCompositionLayerFlags;
	
	class CompositionLayer
	{
		public:
			virtual ~CompositionLayer() = default;
			
			virtual operator const XrCompositionLayerBaseHeader &() const = 0;
			
			virtual XrStructureType GetType() const = 0;
			
			virtual const void *GetNext() const = 0;
			virtual void SetNext(const void *next) = 0;
			
			virtual CompositionLayerFlags GetFlags() const = 0;
			virtual void SetFlags(CompositionLayerFlags flags) = 0;
			
			virtual XrSpace GetSpace() const = 0;
			virtual void SetSpace(XrSpace space) = 0;
		protected:
			CompositionLayer() = default;
	};
}

#endif
