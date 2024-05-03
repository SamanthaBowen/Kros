#ifndef Kros_Core_Symbolic_Opaques_OpaqueClassCreation_hpp
#define Kros_Core_Symbolic_Opaques_OpaqueClassCreation_hpp

#include <set>
#include <string>

#include "Kros/Core/Symbolic/Function.hpp"
#include "Kros/Core/Symbolic/Opaques/OpaqueClassInfo.hpp"

namespace Kros::Core
{
	class FiatDataClass;
	class Struct;

	struct OpaqueClassCreation
	{
		static FiatDataClass symbolic_type();

		OpaqueClassInfo Info;

		// TODO: privateaccess(opaqueclass)->opaqueclassinit(opaqueclass)!
		Function ClassInitializer;

		explicit OpaqueClassCreation(const Struct& other);

		explicit OpaqueClassCreation
		(
			OpaqueClassInfo info,
			Function classInitializer
		);

		explicit operator Struct() const;

		std::string to_string() const;
	};
};

#include "Kros/Core/Symbolic/FiatDataClass.hpp"
#include "Kros/Core/Symbolic/Struct.hpp"

#endif
