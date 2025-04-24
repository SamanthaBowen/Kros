#ifndef Kros_Core_Symbolic_Opaques_OpaqueClassInit_hpp
#define Kros_Core_Symbolic_Opaques_OpaqueClassInit_hpp

#include <optional>
#include <set>
#include <string>

#include "Kros/Core/Symbolic/Function.hpp"
#include "Kros/Core/Symbolic/Nullable.hpp"

namespace Kros::Core
{
	class FiatDataClass;
	class Struct;

	struct OpaqueClassInit
	{
		using direct_bases = std::tuple<>;
		static FiatDataClass symbolic_type();

		// TODO: _opaqueclass->void!
		Function Initializer;

		// TODO: nullable(nothing->constructor(_opaqueclass))
		Nullable<Function> StandardConstructorFunction;

		// TODO: opaquestubof(_opaqueclass)->void!
		Function Destructor;

		explicit OpaqueClassInit(const Struct& other);

		explicit OpaqueClassInit
		(
			Function initializer,
			std::optional<Function> standardConstructorFunction,
			Function destructor
		);

		explicit operator Struct() const;

		std::string to_string() const;
	};
};

#include "Kros/Core/Symbolic/FiatDataClass.hpp"
#include "Kros/Core/Symbolic/Struct.hpp"

#endif
