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

#ifndef Kros_Aux_Input_detail_MultiOutSignal_hpp
#define Kros_Aux_Input_detail_MultiOutSignal_hpp

#include "../Signal.hpp"

namespace Kros::Aux::Input::detail
{
	template <typename T>
	class MultiOutSignal :
		public OutSignal<T>
	{
		public:
			virtual ~MultiOutSignal() = default;

			virtual void Signal(const T &value) override;
			void AddOther(std::shared_ptr<OutSignal<T>> other);
		private:
			std::vector<std::shared_ptr<OutSignal<T>>> mOthers;
	};

	template <>
	class MultiOutSignal<void> :
		public OutSignal<void>
	{
		public:
			virtual ~MultiOutSignal() = default;

			virtual void Signal() override;
			void AddOther(std::shared_ptr<OutSignal<void>> other);
		private:
			std::vector<std::shared_ptr<OutSignal<void>>> mOthers;
	};

	template <typename T>
	inline void MultiOutSignal<T>::Signal(const T &value)
	{
		for (const auto &other : mOthers)
			other->Signal(value);
	}

	inline void MultiOutSignal<void>::Signal()
	{
		for (const auto &other : mOthers)
			other->Signal();
	}

	template <typename T>
	inline void MultiOutSignal<T>::AddOther(std::shared_ptr<OutSignal<T>> other)
	{
		mOthers.push_back(std::move(other));
	}

	inline void MultiOutSignal<void>::AddOther(std::shared_ptr<OutSignal<void>> other)
	{
		mOthers.push_back(std::move(other));
	}
}

#endif
