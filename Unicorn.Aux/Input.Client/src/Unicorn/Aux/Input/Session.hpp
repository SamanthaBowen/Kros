#ifndef Unicorn_Aux_Input_Session_hpp
#define Unicorn_Aux_Input_Session_hpp

#include <unordered_map>

#include "Component.hpp"

namespace Unicorn::Aux::Input
{
	class Session
	{
		public:
			static Session &GetInstance();

			template <typename T = void>
			Component<T> GetComponent(const Utils::Id &id) const;

			template <typename T>
			Component<T> ExportComponent(Utils::Id &&id, const ComponentInfo &info);
		private:
			static Session mInstance;

			std::unordered_map<Utils::Id, detail::ComponentImpl> mComponents;

			Session();

			Component<void> GetComponentImpl(const Utils::Id &id) const;
			Component<void> ExportComponentImpl(Utils::Id &&id, std::type_index type, const ComponentInfo &info);
	};

	inline Session &Session::GetInstance()
	{
		return mInstance;
	}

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
	Component<T> Session::ExportComponent(Utils::Id &&id, const ComponentInfo &info)
	{
		return Component<T>(ExportComponentImpl(std::move(id), typeid(T), info));
	}
}

#endif
