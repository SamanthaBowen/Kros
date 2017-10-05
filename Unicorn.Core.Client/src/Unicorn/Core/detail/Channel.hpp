#ifndef Unicorn_Core_detail_Channel_hpp
#define Unicorn_Core_detail_Channel_hpp

namespace Unicorn
{
namespace Core
{
namespace detail
{
	class LocalRuntime;

	class Channel
	{
		friend class detail::LocalRuntime;

		public:
			Channel();

		private:
			int mFromSysFd;
			int mToSysFd;

			void Touch();
	};
}
}
}

#endif
