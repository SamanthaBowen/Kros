#ifndef Unicorn_Aux_X11_IdentifiedObject_hpp
#define Unicorn_Aux_X11_IdentifiedObject_hpp

#include <cstdint>

namespace Unicorn::Aux::X11
{
	class IdentifiedObject
	{
		public:
			uint32_t GetId() const;
		protected:
			IdentifiedObject(uint32_t id);
		private:
			uint32_t mId;
	};

	inline IdentifiedObject::IdentifiedObject(uint32_t id) :
		mId(id)
	{
	}

	inline uint32_t IdentifiedObject::GetId() const
	{
		return mId;
	}
}

#endif
