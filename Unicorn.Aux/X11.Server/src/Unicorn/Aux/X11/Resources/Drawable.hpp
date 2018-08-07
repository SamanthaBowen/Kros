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

			void SetSize(Size size);
			void SetSize(uint16_t width, uint16_t height);
			void SetWidth(uint16_t width);
			void SetHeight(uint16_t height);
		private:
			Size mSize;
			uint8_t mDepth;
	};

	inline Size Drawable::GetSize() const
	{
		return mSize;
	}

	inline void Drawable::SetSize(uint16_t width, uint16_t height)
	{
		SetSize(Size(width, height));
	}

	inline void Drawable::SetWidth(uint16_t width)
	{
		SetSize(width, mSize.Height);
	}

	inline void Drawable::SetHeight(uint16_t height)
	{
		SetSize(mSize.Width, height);
	}

	inline uint8_t Drawable::GetDepth() const
	{
		return mDepth;
	}
}
}
}

#endif
