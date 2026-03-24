/*
	Viejo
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

#ifndef Viejo_Method_hpp
#define Viejo_Method_hpp

#include <array>
#include <string>
#include <mono/metadata/debug-helpers.h>
#include <mono/metadata/metadata.h>
#include "MethodSignature.hpp"

namespace Mono
{
	class Class;
	class Parameter;
	class UnhandledObject;
	
	class Method
	{
		public:
			using InternalType = MonoMethod;
			
			Method(const Method& other) = default;
			Method(Method&& other) = default;
			
			Method(MonoMethod* internal);
			
			~Method();
			
			MonoMethod* GetInternal() const;
			Class GetClass() const;
			std::string GetName() const;
			MethodSignature GetSignature() const;
			bool GetIsInstanceMethod() const;
			std::vector<Parameter> GetParameters() const;
			
			template <typename Return = UnhandledObject>
			Return Invoke() const;
			
			// TODO: template <typename Return = UnhandledObject, typename Arg0, typename... ArgsR> Return Invoke(Arg0&& arg0, ArgsR&&... argsR) const;
			
			template <typename Return = UnhandledObject, typename... Args>
			Return InvokeDirect(Args&&... args) const;
			
			// TODO: template <typename Return = UnhandledObject, typename... Args> Return InvokeUnchecked(Args&&... args) const;
		private:
			MonoMethod* mInternal;
			
			template <size_t L>
			UnhandledObject InvokeDirectImpl(const std::vector<Type>& argTypes, std::array<void*, L>& args) const;
			
			template <size_t L, typename Arg0, typename... ArgsR>
			UnhandledObject InvokeDirectImpl(const std::vector<Type>& argTypes, std::array<void*, L>& args, Arg0&& arg0, ArgsR&&... argsRemaining) const;
	};
}

#include "Domain.hpp"
#include "Class.hpp"
#include "Parameter.hpp"
#include "Object.hpp"
#include "Exception.hpp"
#include "detail/TypeTraits.hpp"

namespace Mono
{
	/*
	inline Method::Method(Method&& other) :
		mInternal(std::exchange(other.mInternal, nullptr))
	{
	}
	*/
	
	inline Method::Method(MonoMethod* internal) :
		mInternal(internal)
	{
	}
	
	inline Method::~Method()
	{
	}
	
	inline MonoMethod* Method::GetInternal() const
	{
		return mInternal;
	}
	
	inline Class Method::GetClass() const
	{
		return mono_method_get_class(mInternal);
	}
	
	inline std::string Method::GetName() const
	{
		return std::string(mono_method_get_name(mInternal));
	}
	
	inline MethodSignature Method::GetSignature() const
	{
		return mono_method_signature(mInternal);
	}
	
	inline bool Method::GetIsInstanceMethod() const
	{
		return GetSignature().GetIsInstanceMethod();
	}
	
	inline std::vector<Parameter> Method::GetParameters() const
	{
		std::vector<Parameter> parameters;
		
		const auto& signature = GetSignature();
		const auto& types = signature.GetParameterTypes();
		std::vector<const char *> names(types.size());
		mono_method_get_param_names(mInternal, names.data());
		
		parameters.reserve(types.size());
		
		for (size_t i = 0; i < parameters.size(); ++i)
		{
			parameters.push_back
			(
				Parameter
				(
					i, types[i], names[i],
					mono_signature_param_is_out(signature.GetInternal(), i)
				)
			);
		}
		
		return parameters;
	}
	
	template <typename Return>
	Return Method::Invoke() const
	{
		return InvokeDirect<Return>();
	}
	
	template <typename Return, typename... Args>
	Return Method::InvokeDirect(Args&&... args) const
	{
		constexpr size_t argsCount = sizeof...(args);
		
		const auto& signature = GetSignature();
		
		std::vector<Type> argTypes;
		argTypes.reserve(argsCount);
		
		const auto& paramTypes = signature.GetParameterTypes();
		
		if (signature.GetIsInstanceMethod())
		{
			if (signature.GetHasExplicitThis())
				throw std::logic_error("Viejo does not know how to handle methods with explicit this.");
			
			if (argsCount != (1 + paramTypes.size()))
				throw std::invalid_argument("Argument count mismatch.");
			
			argTypes.push_back(GetClass());
			
			for (size_t paramI = 0; paramI < paramTypes.size(); ++paramI)
				argTypes.push_back(paramTypes[paramI]);
		}
		else
		{
			if (argsCount != paramTypes.size())
				throw std::invalid_argument("Argument count mismatch.");
			
			for (size_t paramI = 0; paramI < paramTypes.size(); ++paramI)
				argTypes.push_back(paramTypes[paramI]);
		}
		
		std::array<void*, argsCount> monoArgs;
		
		return Return(InvokeDirectImpl(argTypes, monoArgs, std::forward<Args>(args)...));
	}
	
	template <size_t L>
	UnhandledObject Method::InvokeDirectImpl(const std::vector<Type>& argTypes, std::array<void*, L>& args) const
	{
		// TODO: Support exceptions.
		
		const auto& signature = GetSignature();
		
		// UnhandledObjects are OK since it will just be a temporary object.
		
		void* monoThis;
		void** monoArgs;
		
		if (signature.GetIsInstanceMethod())
		{
			if (signature.GetHasExplicitThis())
				throw std::logic_error("Viejo does not know how to handle methods with explicit this.");
			
			if constexpr (L >= 1)
			{
				monoThis = std::get<0>(args);
				monoArgs = args.data() + 1;
			}
			else
				throw std::logic_error("Argument count mismatch.");
		}
		else
		{
			monoThis = nullptr;
			monoArgs = args.data();
		}
		
		UnhandledObject exception(nullptr);
		UnhandledObject result = mono_runtime_invoke(mInternal, monoThis, monoArgs, &exception.mInternal);
		
		if (exception.GetIsNotNull())
			throw Exception(exception);
		else
			return result;
	}
	
	template <size_t L, typename Arg0, typename... ArgsR>
	UnhandledObject Method::InvokeDirectImpl(const std::vector<Type>& argTypes, std::array<void*, L>& args, Arg0&& arg0, ArgsR&&... argsRemaining) const
	{
		const size_t argIndex = args.size() - (1 + sizeof...(ArgsR));
		
		return
			detail::TypeTraits<Arg0>::Set
			(
				[this, argIndex, &argTypes, &args, &argsRemaining...](void* arg)
				{
					args[argIndex] = arg;
					return InvokeDirectImpl(argTypes, args, std::forward<ArgsR>(argsRemaining)...);
				},
				std::forward<Arg0>(arg0),
				argTypes[argIndex],
				Domain::GetCurrent
			);
	}
}

#endif
