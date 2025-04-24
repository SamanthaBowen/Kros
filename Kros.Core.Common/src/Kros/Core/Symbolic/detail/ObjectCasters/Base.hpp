#ifndef Kros_Core_Symbolic_detail_ObjectCasters_Base_hpp
#define Kros_Core_Symbolic_detail_ObjectCasters_Base_hpp

namespace Kros::Core
{
	class Object;
}

namespace Kros::Core::detail
{
	// Exposition
	/*
	template <typename T>
	struct ObjectCaster
	{
		static bool Is(const Object& obj);
		static Object ToObject(const T& val);
		static T FromObject(const Object& obj);
	}
	*/
	
	template <typename T, typename Enabled = void>
	class ObjectCaster;
}

#endif
