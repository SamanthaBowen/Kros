#ifndef Viejo_MethodDescription_hpp
#define Viejo_MethodDescription_hpp

#include <string_view>
#include <mono/metadata/debug-helpers.h>

namespace Mono
{
	class MethodDescription
	{
		public:
			MethodDescription(const MethodDescription &other) = delete;
			
			// TODO: MethodDescription(std::string_view name, );
			~MethodDescription();
			
			constexpr MonoMethodDesc* GetInternal();
			
			int ExecuteMain(Assembly &assembly, int argc, char** argv);
		private:
			MonoMethodDesc* mInternal;
	};
	
	inline MethodDescription::~MethodDescription()
	{
		if (mInternal)
			mono_method_desc_free(mInternal);
	}
	
	inline constexpr MonoMethodDesc* MethodDescription::GetInternal()
	{
		return mInternal;
	}
}

#endif
