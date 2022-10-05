#ifndef Kros_Core_Symbolic_detail_CustomObjectConverter_hpp
#define Kros_Core_Symbolic_detail_CustomObjectConverter_hpp

#include <memory>
#include <type_traits>
#include <iostream>

#include <Kros/Utils/Casts.hpp>

#include "Kros/Core/Symbolic/Opaque.hpp"
#include "Kros/Core/Symbolic/Object.hpp"

namespace Kros::Core
{
	class Opaque;
}

namespace Kros::Core::detail
{
	template <typename T, typename Enabled = void>
	class CustomObjectConverter;

	template <typename T>
	class CustomObjectConverter<std::shared_ptr<T>, std::enable_if_t<std::is_base_of_v<Opaque, T>>>
	{
		public:
			static Object ToObject(const std::shared_ptr<T>& obj)
			{
				return (std::shared_ptr<Opaque>)obj;
			}

			static std::shared_ptr<T> FromObject(const Object& obj)
			{
				auto opaque = (std::shared_ptr<Opaque>)obj;
				return Utils::checked_dynamic_pointer_cast<T>(move(opaque));
			}
	};

	template <typename T>
	class CustomObjectConverter<const T&, std::enable_if_t<std::is_base_of_v<Opaque, T>>>
	{
		public:
			static const T& FromObject(const Object& obj)
			{
				return *((std::shared_ptr<T>)obj);
			}
	};

	template <typename T>
	class CustomObjectConverter<T&, std::enable_if_t<std::is_base_of_v<Opaque, T>>>
	{
		public:
			static T& FromObject(const Object& obj)
			{
				return *((std::shared_ptr<T>)obj);
			}
	};
}

#endif
