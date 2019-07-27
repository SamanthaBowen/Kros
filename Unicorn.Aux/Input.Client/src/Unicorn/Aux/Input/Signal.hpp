#ifndef Unicorn_Aux_Input_Signal_hpp
#define Unicorn_Aux_Input_Signal_hpp

#include <functional>
#include <boost/signals2/connection.hpp>

#include "Source.hpp"

namespace Unicorn::Aux::Input
{
	template <typename T>
	class InSignal :
		public virtual Source
	{
		public:
			virtual ~InSignal() = default;

			virtual boost::signals2::connection AddSignaledHandler(std::function<void (const T &value)> handler) = 0;
	};

	template <>
	class InSignal<void> :
		public virtual Source
	{
		public:
			virtual ~InSignal() = default;

			virtual boost::signals2::connection AddSignaledHandler(std::function<void ()> handler) = 0;
	};

	template <typename T>
	class OutSignal :
		public virtual Source
	{
		public:
			virtual ~OutSignal() = default;

			virtual void Signal(const T &value) = 0;
	};

	template <>
	class OutSignal<void> :
		public virtual Source
	{
		public:
			virtual ~OutSignal() = default;

			virtual void Signal() = 0;
	};
}

#endif
