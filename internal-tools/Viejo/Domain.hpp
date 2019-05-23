#ifndef Viejo_Domain_hpp
#define Viejo_Domain_hpp

#include <string>
#include <string_view>
#include <mono/metadata/appdomain.h>
#include <mono/jit/jit.h>

namespace Mono
{
	class Assembly;
	class UnhandledObject;
	class UnhandledString;
	class ValueObject;
	
	namespace detail
	{
		template <typename T>
		struct TypeTraits;
	}
	
	class Domain
	{
		public:
			static Domain GetCurrent();
			
			Domain(const Domain &other) = delete;
			
			explicit Domain(std::string name);
			~Domain();
			
			constexpr MonoDomain* GetInternal();
			
			// TODO: Take std::filesystem::path
			Assembly OpenAssembly(std::string filepath);
			
			template <typename T>
			std::enable_if_t<detail::TypeTraits<T>::IsValueType, UnhandledObject> Box(T value);
			
			UnhandledString NewString(const std::string_view &text);
			UnhandledString NewString(const std::u16string_view &text);
			
			int ExecuteMain(Assembly &assembly, int argc, char** argv);
		private:
			MonoDomain* mInternal;
			bool mOwns;
			// TODO: enum { Jit, Interpreter } mRuntimeMode;
			
			Domain(MonoDomain* internal);
			
			UnhandledObject Box(ValueObject value);
	};
}

#include "Assembly.hpp"
#include "Class.hpp"
#include "UnhandledObject.hpp"
#include "UnhandledString.hpp"
#include "detail/TypeTraits.hpp"

namespace Mono
{
	Domain Domain::GetCurrent()
	{
		return mono_domain_get();
	}
	
	inline Domain::Domain(std::string name) :
		mInternal(mono_jit_init(name.c_str())),
		mOwns(true)
	{
	}
	
	inline Domain::Domain(MonoDomain* internal) :
		mInternal(internal),
		mOwns(false)
	{
	}
	
	inline Domain::~Domain()
	{
		if (mOwns and mInternal)
			mono_jit_cleanup(mInternal);
	}
	
	inline constexpr MonoDomain* Domain::GetInternal()
	{
		return mInternal;
	}
	
	inline Assembly Domain::OpenAssembly(std::string filepath)
	{
		auto assembly = mono_domain_assembly_open(mInternal, filepath.c_str());
		
		if (assembly)
			return assembly;
		else
			throw std::runtime_error("Failed to open assembly.");
	}
	
	template <typename T>
	std::enable_if_t<detail::TypeTraits<T>::IsValueType, UnhandledObject> Domain::Box(T value)
	{
		return UnhandledObject(mono_value_box(mInternal, detail::TypeTraits<T>::GetClass().GetInternal(), &value));
	}
	
	inline UnhandledObject Domain::Box(ValueObject value)
	{
		return mono_value_box(mInternal, value.GetClass().GetInternal(), value.GetData());
	}
	
	inline UnhandledString Domain::NewString(const std::string_view &text)
	{
		return mono_string_new_len(mInternal, text.data(), text.size());
	}
	
	inline UnhandledString Domain::NewString(const std::u16string_view &text)
	{
		return mono_string_new_utf16(mInternal, (const uint16_t *)(text.data()), text.size());
	}
	
	inline int Domain::ExecuteMain(Assembly &assembly, int argc, char** argv)
	{
		return mono_jit_exec(mInternal, assembly.GetInternal(), argc, argv);
	}
}

#endif
