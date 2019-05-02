#ifndef Viejo_Method_hpp
#define Viejo_Method_hpp

#include <array>
#include <string>
#include <mono/metadata/debug-helpers.h>
#include "MethodSignature.hpp"

namespace Mono
{
	class Class;
	class UnhandledObject;
	
	class Method
	{
		public:
			using InternalType = MonoMethod;
			
			Method(const Method& other) = delete;
			Method(Method&& other);
			
			Method(MonoMethod* internal);
			
			~Method();
			
			MonoMethod* GetInternal();
			Class GetClass();
			std::string GetName();
			MethodSignature GetSignature();
			
			// NOTE: `Invoke` will make no attempt to cast args. Make sure you get `Args` exactly right!
			
			template <typename... Args>
			UnhandledObject Invoke(std::nullptr_t this_, Args... args);
			template <typename This, typename... Args>
			UnhandledObject Invoke(This this_, Args... args);
		private:
			MonoMethod* mInternal;
	};
}

#include "Class.hpp"
#include "Object.hpp"

namespace Mono
{
	namespace detail
	{
		void* Pass(bool& arg) { return &arg; }
		void* Pass(int8_t& arg) { return &arg; }
		void* Pass(uint8_t& arg) { return &arg; }
		void* Pass(int16_t& arg) { return &arg; }
		void* Pass(uint16_t& arg) { return &arg; }
		void* Pass(int32_t& arg) { return &arg; }
		void* Pass(uint32_t& arg) { return &arg; }
		void* Pass(int64_t& arg) { return &arg; }
		void* Pass(uint64_t& arg) { return &arg; }
		void* Pass(const UnhandledObject& arg) { return arg.GetInternal(); }
		void* Pass(Object arg) { return arg.GetInternal(); }
	}
	
	inline Method::Method(Method &&other) :
		mInternal(std::exchange(other.mInternal, nullptr))
	{
	}
	
	inline Method::Method(MonoMethod* internal) :
		mInternal(internal)
	{
	}
	
	inline Method::~Method()
	{
	}
	
	inline MonoMethod* Method::GetInternal()
	{
		return mInternal;
	}
	
	inline Class Method::GetClass()
	{
		return mono_method_get_class(mInternal);
	}
	
	inline std::string Method::GetName()
	{
		return std::string(mono_method_get_name(mInternal));
	}
	
	inline MethodSignature Method::GetSignature()
	{
		return mono_method_signature(mInternal);
	}
	
	template <typename... Args>
	UnhandledObject Method::Invoke(std::nullptr_t this_, Args... args)
	{
		std::array<void*, sizeof...(Args)> monoArgs { detail::Pass(args)... };
		
		// TODO: Support exceptions.
		// UnhandledObjects are OK since it will just be a temporary object.
		return mono_runtime_invoke(mInternal, this_, monoArgs.data(), nullptr);
	}
	
	template <typename This, typename... Args>
	UnhandledObject Method::Invoke(This this_, Args... args)
	{
		std::array<void*, sizeof...(Args)> monoArgs { detail::Pass(args)... };
		
		// TODO: Support exceptions.
		// UnhandledObjects are OK since it will just be a temporary object.
		return mono_runtime_invoke(mInternal, detail::Pass(this_), monoArgs.data(), nullptr);
	}
}

#endif
