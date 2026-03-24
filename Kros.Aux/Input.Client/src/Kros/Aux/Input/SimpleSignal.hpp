/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#ifndef Kros_Aux_Input_SimpleSignal_hpp
#define Kros_Aux_Input_SimpleSignal_hpp

#include <boost/signals2/signal.hpp>

#include "Signal.hpp"

namespace Kros::Aux::Input
{
	/*!
		\brief An OutSignal and InSignal that is signaled by itself.

		\tparam T The type of data sent with each event occurence.
	*/
	template <typename T>
	class SimpleSignal :
		public InSignal<T>, public OutSignal<T>
	{
		public:
			virtual ~SimpleSignal() = default;

			virtual void Signal(const T &value) override;
			virtual boost::signals2::connection AddSignaledHandler(std::function<void (const T &value)> handler) override;
		private:
			boost::signals2::signal<void (const T &value)> mSignaled;
	};

	template <>
	class SimpleSignal<void> :
		public InSignal<void>, public OutSignal<void>
	{
		public:
			virtual ~SimpleSignal() = default;

			virtual void Signal() override;
			virtual boost::signals2::connection AddSignaledHandler(std::function<void ()> handler) override;
		private:
			boost::signals2::signal<void ()> mSignaled;
	};

	template <typename T>
	inline void SimpleSignal<T>::Signal(const T &value)
	{
		mSignaled(value);
	}

	inline void SimpleSignal<void>::Signal()
	{
		mSignaled();
	}

	template <typename T>
	inline boost::signals2::connection SimpleSignal<T>::AddSignaledHandler(std::function<void (const T &value)> handler)
	{
		return mSignaled.connect(std::move(handler));
	}

	inline boost::signals2::connection SimpleSignal<void>::AddSignaledHandler(std::function<void ()> handler)
	{
		return mSignaled.connect(std::move(handler));
	}
}

#endif
