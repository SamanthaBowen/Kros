#ifndef Unicorn_Aux_X11_Drawable_hpp
#define Unicorn_Aux_X11_Drawable_hpp

#include "Unicorn/Aux/X11/Size.hpp"

#include "Resource.hpp"

namespace Unicorn
{
namespace Aux
{
namespace X11
{
	class Drawable :
		public Resource
	{
		public:
			Size GetSize() const;
			uint8_t GetDepth() const;
		protected:
			Drawable(uint32_t id, Size size, uint8_t depth);
		private:
			Size mSize;
			uint8_t mDepth;
	};

	inline Size Drawable::GetSize() const
	{
		return mSize;
	}

	inline uint8_t Drawable::GetDepth() const
	{
		return mDepth;
	}
}
}
}

#endif
