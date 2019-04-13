#ifndef Unicorn_Aux_Input_Component_hpp
#define Unicorn_Aux_Input_Component_hpp

#include <boost/signals2/signal.hpp>

namespace Unicorn::Aux::Input
{
	template <typename T>
	class Component
	{
		public:
			virtual ~Component() = default;

			template <typename Func>
			boost::signals2::connection AddUpdatedHandler(Func &&func);
		private:
			boost::signals2::signal<void(T)> mUpdated;
	};

	template <typename T>
	template <typename Func>
	boost::signals2::connection Component<T>::AddUpdatedHandler(Func &&func)
	{
		return mUpdated.connect(func);
	}
}

#endif
