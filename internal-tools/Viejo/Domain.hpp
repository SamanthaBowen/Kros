#ifndef Viejo_Domain_hpp
#define Viejo_Domain_hpp

#include <string>
#include <mono/jit/jit.h>

#include "Assembly.hpp"

namespace Mono
{
	class UnhandledObject;
	
	class Domain
	{
		public:
			Domain(const Domain &other) = delete;
			
			explicit Domain(std::string name);
			~Domain();
			
			constexpr MonoDomain* GetInternal();
			
			// TODO: Take std::filesystem::path
			Assembly OpenAssembly(std::string filepath);
			
			UnhandledObject Box(bool value);
			UnhandledObject Box(int8_t value);
			UnhandledObject Box(int16_t value);
			UnhandledObject Box(int32_t value);
			UnhandledObject Box(int64_t value);
			UnhandledObject Box(uint8_t value);
			UnhandledObject Box(uint16_t value);
			UnhandledObject Box(uint32_t value);
			UnhandledObject Box(uint64_t value);
			
			int ExecuteMain(Assembly &assembly, int argc, char** argv);
		private:
			MonoDomain* mInternal;
			// TODO: enum { Jit, Interpreter } mRuntimeMode;
	};
}

#include "Class.hpp"
#include "Object.hpp"

namespace Mono
{
	inline Domain::Domain(std::string name) :
		mInternal(mono_jit_init(name.c_str()))
	{
	}
	
	inline Domain::~Domain()
	{
		if (mInternal)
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
	
	UnhandledObject Domain::Box(bool value)
	{
		return UnhandledObject(mono_value_box(mInternal, GetBooleanClass().GetInternal(), &value));
	}
	
	UnhandledObject Domain::Box(int8_t value)
	{
		return UnhandledObject(mono_value_box(mInternal, GetSByteClass().GetInternal(), &value));
	}
	
	UnhandledObject Domain::Box(int16_t value)
	{
		return UnhandledObject(mono_value_box(mInternal, GetInt16Class().GetInternal(), &value));
	}
	
	UnhandledObject Domain::Box(int32_t value)
	{
		return UnhandledObject(mono_value_box(mInternal, GetInt32Class().GetInternal(), &value));
	}
	
	UnhandledObject Domain::Box(int64_t value)
	{
		return UnhandledObject(mono_value_box(mInternal, GetInt64Class().GetInternal(), &value));
	}
	
	UnhandledObject Domain::Box(uint8_t value)
	{
		return UnhandledObject(mono_value_box(mInternal, GetByteClass().GetInternal(), &value));
	}
	
	UnhandledObject Domain::Box(uint16_t value)
	{
		return UnhandledObject(mono_value_box(mInternal, GetUInt16Class().GetInternal(), &value));
	}
	
	UnhandledObject Domain::Box(uint32_t value)
	{
		return UnhandledObject(mono_value_box(mInternal, GetUInt32Class().GetInternal(), &value));
	}
	
	UnhandledObject Domain::Box(uint64_t value)
	{
		return UnhandledObject(mono_value_box(mInternal, GetUInt64Class().GetInternal(), &value));
	}
	
	inline int Domain::ExecuteMain(Assembly &assembly, int argc, char** argv)
	{
		return mono_jit_exec(mInternal, assembly.GetInternal(), argc, argv);
	}
}

#endif
