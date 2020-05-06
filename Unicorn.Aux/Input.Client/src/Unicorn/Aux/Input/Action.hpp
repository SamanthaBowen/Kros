#ifndef Unicorn_Aux_Input_Action_hpp
#define Unicorn_Aux_Input_Action_hpp

#include <memory>
#include <typeindex>

#include <Unicorn/Utils/Text/utf.hpp>

#include "Variable.hpp"
#include "Signal.hpp"

namespace Unicorn::Aux::Input
{
	class ActionSet;

	namespace detail
	{
		class ActionImpl;
		class ActionSetImpl;
	}

	struct ActionInfo
	{
		Utils::Text::utf8 Name;
	};

	template <typename T = void>
	class Action;

	template <>
	class Action<void>
	{
		friend ActionSet;
		friend detail::ActionSetImpl;

		template <typename U>
		friend class Input::Action;

		public:
			bool operator==(const Action &rhs) const;
			bool operator!=(const Action &rhs) const;
			size_t hash_code() const;

			ActionSet GetActionSet() const;
			const Utils::Text::utf8 &GetId() const;

			std::type_index GetType() const;
			const ActionInfo &GetInfo() const;
		private:
			const detail::ActionImpl *mImpl;

			Action(const detail::ActionImpl *impl);
	};

	template <typename T>
	class Action :
		public Action<void>
	{
		public:
			template <typename U>
			explicit Action(Action<U> other);
		private:
			Action(const detail::ActionImpl *impl);
	};

	template <typename T>
	using VariableAction = Action<std::shared_ptr<Variable<T>>>;

	template <typename T>
	using OutSignalAction = Action<std::shared_ptr<OutSignal<T>>>;

	template <typename T>
	using InSignalAction = Action<std::shared_ptr<InSignal<T>>>;

	std::string to_string(Action<void> obj);
}

#include "ActionSet.hpp"

namespace Unicorn::Aux::Input
{
	inline std::string to_string(Action<void> obj)
	{
		return obj.GetActionSet().GetId().ReverseDomainName + "." + obj.GetId();
	}

	template <typename T>
	inline Action<T>::Action(const detail::ActionImpl *impl) :
		Action<void>(impl)
	{
	}

	template <typename T>
	template <typename U>
	inline Action<T>::Action(Action<U> other) :
		Action<void>(other.mImpl)
	{
		if (other.GetType() != typeid(T))
			throw std::logic_error("Wrong action type.");
	}

	inline bool Action<void>::operator==(const Action<void> &rhs) const
	{
		return mImpl == rhs.mImpl;
	}

	inline bool Action<void>::operator!=(const Action<void> &rhs) const
	{
		return mImpl != rhs.mImpl;
	}

	inline size_t Action<void>::hash_code() const
	{
		return std::hash<decltype(mImpl)>()(mImpl);
	}
}

namespace std
{
	template <>
	struct hash<Unicorn::Aux::Input::Action<void>>
	{
		size_t operator()(Unicorn::Aux::Input::Action<void> obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
