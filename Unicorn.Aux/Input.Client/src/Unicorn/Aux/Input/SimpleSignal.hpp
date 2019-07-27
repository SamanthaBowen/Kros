#ifndef Unicorn_Aux_Input_SimpleSignal_hpp
#define Unicorn_Aux_Input_SimpleSignal_hpp

#include <boost/signals2/signal.hpp>

#include "Signal.hpp"

namespace Unicorn::Aux::Input
{
	template <typename T>
	class SimpleSignal :
		public InSignal<T>, public OutSignal<T>
	{
		public:
			virtual ~SimpleSignal() = default;

			virtual void Signal(const T &value) override;
			virtual boost::signals2::connection AddSignaledHandler(std::function<void (const T &value)> handler) const override;
		private:
			boost::signals2::signal<void (const T &value)> mSignaled;
	};

	template <typename T>
	void SimpleSignal<T>::Signal(const T &value)
	{
		mSignaled(value);
	}

	template <typename T>
	boost::signals2::connection SimpleSignal<T>::AddSignaledHandler(std::function<void (const T &value)> handler) const
	{
		return mSignaled.connect(handler);
	}
}

#endif
