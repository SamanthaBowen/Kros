#ifndef Unicorn_Core_detail_Channel_hpp
#define Unicorn_Core_detail_Channel_hpp

namespace Unicorn
{
namespace Core
{
namespace detail
{
	class Channel
	{
		public:
			Channel();
		// HACK: This is supposed to be private.
		public:
			int mFromSysFd;
			int mToSysFd;
	};
}
}
}

#endif
