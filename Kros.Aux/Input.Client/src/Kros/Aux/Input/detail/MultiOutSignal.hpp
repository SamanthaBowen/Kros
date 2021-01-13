#ifndef Unicorn_Aux_Input_detail_MultiOutSignal_hpp
#define Unicorn_Aux_Input_detail_MultiOutSignal_hpp

#include "../Signal.hpp"

namespace Unicorn::Aux::Input::detail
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
