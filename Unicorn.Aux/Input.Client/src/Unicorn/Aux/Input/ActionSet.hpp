#ifndef Unicorn_Aux_Input_ActionSet_hpp
#define Unicorn_Aux_Input_ActionSet_hpp

#include <unordered_map>
#include <Unicorn/Utils/Id.hpp>

namespace Unicorn::Aux::Input
{
	class Session;

	struct ActionInfo;

	template <typename T>
	class Action;

	namespace detail
	{
		class ActionSetImpl;
		class ActionImpl;
	}

	struct ActionSetInfo
	{
		Utils::Text::utf8 Name;
		uint32_t OpenxrPriority;
	};

	class ActionSet
	{
		friend Session;
		friend detail::ActionSetImpl;

		public:
			class const_iterator
			{
				friend ActionSet;

				public:
					bool operator !=(const const_iterator &rhs) const;

					Action<void> operator *() const;
					const_iterator &operator ++();
				private:
					using internal_iterator =
						std::unordered_map<Utils::Text::utf8, std::unique_ptr<detail::ActionImpl>>::const_iterator;

					internal_iterator mInternal;

					const_iterator(internal_iterator obj);
			};

			bool operator==(const ActionSet &rhs) const;
			bool operator!=(const ActionSet &rhs) const;
			size_t hash_code() const;

			const_iterator begin() const;
			const_iterator end() const;

			const Utils::Id &GetId() const;
			const ActionSetInfo &GetInfo() const;

			template <typename T = void>
			Action<T> GetAction(Utils::Text::utf8_view id) const;

			template <typename T>
			Action<T> ExportAction(Utils::Text::utf8 id, ActionInfo &&info) const;
		private:
			detail::ActionSetImpl *mImpl;

			ActionSet(detail::ActionSetImpl *impl);

			Action<void> GetActionImpl(Utils::Text::utf8_view id) const;
			Action<void> ExportActionImpl(Utils::Text::utf8 id, std::type_index type, ActionInfo &&info) const;
	};
}

#include "Action.hpp"

namespace Unicorn::Aux::Input
{
	inline bool ActionSet::const_iterator::operator !=(const ActionSet::const_iterator &rhs) const
	{
		return mInternal != rhs.mInternal;
	}

	inline std::string to_string(ActionSet obj)
	{
		return obj.GetId().ReverseDomainName;
	}

	inline bool ActionSet::operator==(const ActionSet &rhs) const
	{
		return mImpl == rhs.mImpl;
	}

	inline bool ActionSet::operator!=(const ActionSet &rhs) const
	{
		return mImpl != rhs.mImpl;
	}

	inline size_t ActionSet::hash_code() const
	{
		return std::hash<decltype(mImpl)>()(mImpl);
	}

	template <typename T>
	inline Action<T> ActionSet::GetAction(Utils::Text::utf8_view id) const
	{
		const auto action = GetActionImpl(id);

		if constexpr (std::is_same_v<T, void>())
			return action;
		else
		{
			if (action.GetType() != typeid(T))
				throw std::logic_error("Wrong action type.");

			return Action<T>(action);
		}
	}

	template <typename T>
	Action<T> ActionSet::ExportAction(Utils::Text::utf8 id, ActionInfo &&info) const
	{
		return Action<T>(ExportActionImpl(std::move(id), typeid(T), std::move(info)));
	}
}

namespace std
{
	template <>
	struct hash<Unicorn::Aux::Input::ActionSet>
	{
		size_t operator()(Unicorn::Aux::Input::ActionSet obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
