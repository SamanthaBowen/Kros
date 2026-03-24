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

#ifndef Kros_Aux_Input_detail_MultiInSignal_hpp
#define Kros_Aux_Input_detail_MultiInSignal_hpp

#include <vector>

#include "../Signal.hpp"

namespace Kros::Aux::Input::detail
{
	template <typename T>
	class MultiInSignal :
		public InSignal<T>
	{
		public:
			virtual ~MultiInSignal() = default;

			virtual boost::signals2::connection AddSignaledHandler(std::function<void (const T &value)> handler) override;
			void AddOther(std::shared_ptr<InSignal<T>> other);
		private:
			boost::signals2::signal<void (const T &value)> mSignaled;
			std::vector<std::tuple<std::shared_ptr<InSignal<T>>, boost::signals2::scoped_connection>> mOthers;
	};

	template <>
	class MultiInSignal<void> :
		public InSignal<void>
	{
		public:
			virtual ~MultiInSignal() = default;

			virtual boost::signals2::connection AddSignaledHandler(std::function<void ()> handler) override;
			void AddOther(std::shared_ptr<InSignal<void>> other);
		private:
			boost::signals2::signal<void ()> mSignaled;
			std::vector<std::tuple<std::shared_ptr<InSignal<void>>, boost::signals2::scoped_connection>> mOthers;
	};

	template <typename T>
	inline boost::signals2::connection MultiInSignal<T>::AddSignaledHandler(std::function<void (const T &value)> handler)
	{
		return mSignaled.connect(std::move(handler));
	}

	template <typename T>
	inline void MultiInSignal<T>::AddOther(std::shared_ptr<InSignal<T>> other)
	{
		const auto otherRaw = other.get();

		mOthers.emplace_back
		(
			std::move(other), otherRaw->AddSignaledHandler([this](const auto &v) { mSignaled(v); })
		);
	}

	inline boost::signals2::connection MultiInSignal<void>::AddSignaledHandler(std::function<void ()> handler)
	{
		return mSignaled.connect(std::move(handler));
	}

	inline void MultiInSignal<void>::AddOther(std::shared_ptr<InSignal<void>> other)
	{
		const auto otherRaw = other.get();

		mOthers.emplace_back
		(
			std::move(other), otherRaw->AddSignaledHandler([this]() { mSignaled(); })
		);
	}
}

#endif
