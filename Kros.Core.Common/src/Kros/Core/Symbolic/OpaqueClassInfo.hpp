#ifndef Kros_Core_Symbolic_OpaqueClassInfo_hpp
#define Kros_Core_Symbolic_OpaqueClassInfo_hpp

#include <set>
#include <string>

namespace Kros::Core
{
	class FiatDataClass;
	class OpaqueClass;
	class Struct;

	struct OpaqueClassInfo
	{
		static FiatDataClass symbolic_type();

		std::set<OpaqueClass> DirectBases;

		explicit OpaqueClassInfo(const Struct& other);
		explicit OpaqueClassInfo(std::set<OpaqueClass> directBases);

		explicit operator Struct() const;

		std::string to_string() const;
	};
};

#include "Kros/Core/Symbolic/FiatDataClass.hpp"
#include "Kros/Core/Symbolic/OpaqueClass.hpp"

#endif
