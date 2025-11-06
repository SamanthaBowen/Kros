#ifndef Kros_Core_Symbolic_detail_ObjectCasters_Types_hpp
#define Kros_Core_Symbolic_detail_ObjectCasters_Types_hpp

#include "Base.hpp"

namespace Kros::Core
{
	class Class;
	class ConceptClass;
	class DataClass;
}

namespace Kros::Core::detail
{
	template <>
	struct ObjectCaster<Class>
	{
		static bool Is(const Object& obj);
		static Class FromObject(const Object &obj);
		static Object ToObject(const Class& obj);
	};

	template <>
	struct ObjectCaster<ConceptClass>
	{
		static bool Is(const Object& obj);
		static ConceptClass FromObject(const Object &obj);
		static Object ToObject(const ConceptClass& obj);
	};

	template <>
	struct ObjectCaster<DataClass>
	{
		static bool Is(const Object& obj);
		static DataClass FromObject(const Object &obj);
		static Object ToObject(const DataClass& obj);
	};

	template <>
	struct ObjectCaster<FiatConceptClass>
	{
		static bool Is(const Object& obj);
		static FiatConceptClass FromObject(const Object &obj);
		static Object ToObject(const FiatConceptClass& obj);
	};

	template <>
	struct ObjectCaster<FiatDataClass>
	{
		static bool Is(const Object& obj);
		static FiatDataClass FromObject(const Object &obj);
		static Object ToObject(const FiatDataClass& obj);
	};
}

#endif
