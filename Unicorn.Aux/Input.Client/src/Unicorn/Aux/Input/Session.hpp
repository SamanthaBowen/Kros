#ifndef Unicorn_Aux_Input_Session_hpp
#define Unicorn_Aux_Input_Session_hpp

#include <memory>
#include <unordered_map>

#include "ActionSet.hpp"
#include "Component.hpp"

namespace Unicorn::Aux::Input
{
	/*!
		\brief Represents a user input session that hosts Actions and Components.
	*/
	class Session
	{
		public:
			/*!
				\brief Get singleton instance.
			*/
			static Session &GetInstance();

			/*!
				\brief Get ActionSet by ID.
			*/
			ActionSet GetActionSet(const Utils::Id &id) const;

			/*!
				\brief Create and export ActionSet with given ID and info.
			*/
			ActionSet ExportActionSet(Utils::Id &&id, ActionSetInfo &&info);

			/*!
				\brief Get Component by ID.
			*/
			template <typename T = void>
			Component<T> GetComponent(const Utils::Id &id) const;

			/*!
				\brief Create and export Component with given ID and info.
			*/
			template <typename T>
			Component<T> ExportComponent(Utils::Id &&id, ComponentInfo &&info);
		private:
			std::unordered_map<Utils::Id, std::unique_ptr<detail::ActionSetImpl>> mActionSets;
			std::unordered_map<Utils::Id, std::unique_ptr<detail::ComponentImpl>> mComponents;

			Session();
			~Session();

			Component<void> GetComponentImpl(const Utils::Id &id) const;
			Component<void> ExportComponentImpl(Utils::Id &&id, std::type_index type, ComponentInfo &&info);
	};

	template <typename T>
	inline Component<T> Session::GetComponent(const Utils::Id &id) const
	{
		const auto component = GetComponentImpl(id);

		if constexpr (std::is_same_v<T, void>())
			return component;
		else
		{
			if (component.GetType() != typeid(T))
				throw std::logic_error("Wrong component type.");

			return Component<T>(component);
		}
	}

	template <typename T>
	Component<T> Session::ExportComponent(Utils::Id &&id, ComponentInfo &&info)
	{
		return Component<T>(ExportComponentImpl(std::move(id), typeid(T), std::move(info)));
	}
}

#endif
