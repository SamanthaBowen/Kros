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

#ifndef Viejo_MethodSignature_hpp
#define Viejo_MethodSignature_hpp

#include <vector>
#include <mono/metadata/metadata.h>

namespace Mono
{
	class Class;
	class Type;
	
	class MethodSignature
	{
		public:
			MethodSignature(const MethodSignature& other) = delete;
			MethodSignature(MethodSignature&& other);
			
			MethodSignature(MonoMethodSignature* internal);
			
			~MethodSignature();
			
			MonoMethodSignature* GetInternal() const;
			Type GetReturnType() const;
			bool GetHasExplicitThis() const;
			bool GetIsInstanceMethod() const;
			// TODO: GetCallConvention
			std::vector<Type> GetParameterTypes() const;
		private:
			MonoMethodSignature* mInternal;
	};
}

#include "Type.hpp"

namespace Mono
{
	inline MethodSignature::MethodSignature(MethodSignature &&other) :
		mInternal(std::exchange(other.mInternal, nullptr))
	{
	}
	
	inline MethodSignature::MethodSignature(MonoMethodSignature* internal) :
		mInternal(internal)
	{
	}
	
	inline MethodSignature::~MethodSignature()
	{
	}
	
	inline MonoMethodSignature* MethodSignature::GetInternal() const
	{
		return mInternal;
	}
	
	inline Type MethodSignature::GetReturnType() const
	{
		return mono_signature_get_return_type(mInternal);
	}
	
	inline bool MethodSignature::GetHasExplicitThis() const
	{
		return mono_signature_explicit_this(mInternal);
	}
	
	inline bool MethodSignature::GetIsInstanceMethod() const
	{
		return mono_signature_is_instance(mInternal);
	}
	
	inline std::vector<Type> MethodSignature::GetParameterTypes() const
	{
		std::vector<Type> parameterTypes;
		parameterTypes.reserve(mono_signature_get_param_count(mInternal));
		
		void* itr = nullptr;
		
		for (MonoType* item = mono_signature_get_params(mInternal, &itr); item != nullptr; item = mono_signature_get_params(mInternal, &itr))
			parameterTypes.emplace_back(item);
		
		return parameterTypes;
	}
}

#endif
