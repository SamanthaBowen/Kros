#ifndef Viejo_MethodSignature_hpp
#define Viejo_MethodSignature_hpp

#include <string>
#include <mono/metadata/metadata.h>

#include "Type.hpp"

namespace Mono
{
	class Class;
	
	class MethodSignature
	{
		public:
			MethodSignature(const MethodSignature& other) = delete;
			MethodSignature(MethodSignature&& other);
			
			MethodSignature(MonoMethodSignature* internal);
			
			~MethodSignature();
			
			MonoMethodSignature* GetInternal();
			Type GetReturnType();
			bool GetHasExplicitThis();
			bool GetIsInstanceMethod();
		private:
			MonoMethodSignature* mInternal;
	};
	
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
	
	inline MonoMethodSignature* MethodSignature::GetInternal()
	{
		return mInternal;
	}
	
	inline Type MethodSignature::GetReturnType()
	{
		return mono_signature_get_return_type(mInternal);
	}
	
	inline bool MethodSignature::GetHasExplicitThis()
	{
		return mono_signature_explicit_this(mInternal);
	}
	
	inline bool MethodSignature::GetIsInstanceMethod()
	{
		return mono_signature_is_instance(mInternal);
	}
}

#endif
