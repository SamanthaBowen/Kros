#ifndef Unicorn_Aux_Input_Component_hpp
#define Unicorn_Aux_Input_Component_hpp

#include <memory>
#include <typeindex>
#include <Unicorn/Utils/Id.hpp>

#include "ComponentInfo.hpp"
#include "State.hpp"

namespace Unicorn::Aux::Input
{
	class Session;

	namespace detail
	{
		class ComponentImpl;
	}

	template <typename T = void>
	class Component;

	template <typename T>
	class Path;

	template <>
	class Component<void>
	{
		friend Session;

		template <typename U>
		friend class Input::Path;

		template <typename U>
		friend class Input::Component;

		public:
			// TODO: Should this constructor exist?
			Component(std::nullptr_t np);

			bool operator==(const Component &rhs) const;
			bool operator!=(const Component &rhs) const;
			size_t hash_code() const;

			const Utils::Id &GetId() const;
			std::type_index GetType() const;
			const ComponentInfo &GetInfo() const;
		private:
			const detail::ComponentImpl *mImpl;

			Component(const detail::ComponentImpl *impl);
	};

	template <typename T>
	class Component :
		public Component<void>
	{
		template <typename U>
		friend class Input::Path;

		public:
			// TODO: Should this constructor exist?
			Component(std::nullptr_t np);

			template <typename U>
			explicit Component(Component<U> other);
		private:
			Component(const detail::ComponentImpl *impl);
	};

	template <typename T>
	using StateComponent = Component<std::shared_ptr<State<T>>>;

	inline Component<void>::Component(std::nullptr_t np) :
		Component((const detail::ComponentImpl *)(np))
	{
	}

	template <typename T>
	inline Component<T>::Component(std::nullptr_t np) :
		Component((const detail::ComponentImpl *)(np))
	{
	}

	template <typename T>
	inline Component<T>::Component(const detail::ComponentImpl *impl) :
		Component<void>(impl)
	{
	}

	template <typename T>
	template <typename U>
	inline Component<T>::Component(Component<U> other) :
		Component<void>(other.mImpl)
	{
		if (other.GetType() != typeid(T))
			throw std::logic_error("Wrong component type.");
	}

	inline bool Component<void>::operator==(const Component<void> &rhs) const
	{
		return mImpl == rhs.mImpl;
	}

	inline bool Component<void>::operator!=(const Component<void> &rhs) const
	{
		return mImpl != rhs.mImpl;
	}

	inline size_t Component<void>::hash_code() const
	{
		return std::hash<decltype(mImpl)>()(mImpl);
	}
}

namespace std
{
	template <>
	struct hash<Unicorn::Aux::Input::Component<void>>
	{
		size_t operator()(Unicorn::Aux::Input::Component<void> obj) const
		{
			return obj.hash_code();
		}
	};
}

#include "Path.hpp"

#endif
