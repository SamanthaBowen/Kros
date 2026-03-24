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

#ifndef Kros_Aux_Input_ActionSet_hpp
#define Kros_Aux_Input_ActionSet_hpp

#include <unordered_map>
#include <Kros/Core/Misc/Id.hpp>

namespace Kros::Aux::Input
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

	//! \brief ActionSet metadata.
	struct ActionSetInfo
	{
		Utils::Text::utf8 Name;
		uint32_t OpenxrPriority;	//!< Analogous to priority field in OpenXR XrActionSetCreateInfo.
	};

	/*!
		\brief Represents a set of action that are provided at once.

		This is analogous to OpenXR's XrActionSet.
	*/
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

			const_iterator begin() const;	//!< Get the begin iterator of Actions within this set.
			const_iterator end() const;		//!< Get the end (after-the-last) iterator of Actions within this set.

			const Core::Id &GetId() const;
			const ActionSetInfo &GetInfo() const;

			/*!
				\brief Get the Action within this set that has the given ID.

				\tparam T The action's value type (or void for any action).
				\param id The ID of the Action to look for.
			*/
			template <typename T = void>
			Action<T> GetAction(Utils::Text::utf8_view id) const;

			/*!
				\brief Create and export a new Action with the given ID, info, and value type.

				\tparam T The action's value type.
				\param id The ID of the Action to create and export.
				\param info The info the Action to create and export.
			*/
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

namespace Kros::Aux::Input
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
	struct hash<Kros::Aux::Input::ActionSet>
	{
		size_t operator()(Kros::Aux::Input::ActionSet obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
