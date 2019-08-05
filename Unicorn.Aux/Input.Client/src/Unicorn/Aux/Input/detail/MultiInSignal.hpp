#ifndef Unicorn_Aux_Input_detail_MultiInSignal_hpp
#define Unicorn_Aux_Input_detail_MultiInSignal_hpp

#include <vector>

#include "../Signal.hpp"

namespace Unicorn::Aux::Input::detail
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
