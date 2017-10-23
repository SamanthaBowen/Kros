#ifndef Unicorn_Core_Symbolic_Interop_ImportPrimitives_hpp
#define Unicorn_Core_Symbolic_Interop_ImportPrimitives_hpp

#include "Import.hpp"
#include "Unicorn/Core/Symbolic/Common/Standard.hpp"

namespace Unicorn
{
namespace Core
{
namespace Symbolic
{
	class SymbolicObject;

	namespace Interop
	{
		template <>
		struct ImportType<std::monostate>
		{
			static const Symbol &symbol;
			static inline decltype(auto) expression() { return Common::Standard::Unit::expression(); }

			static SymbolicObject Symbolize(std::monostate obj, const InteropFlags &flags);
			static bool TryLocalize(const SymbolicObject &obj, const InteropFlags &flags, std::monostate &out);
		};

		template <>
		struct ImportType<std::nullptr_t>
		{
			static const Symbol &symbol;
			static inline decltype(auto) expression() { return Common::Standard::Nullable::ApplyUnionOfNone(); }

			static SymbolicObject Symbolize(nullptr_t obj, const InteropFlags &flags);
			static bool TryLocalize(const SymbolicObject &obj, const InteropFlags &flags, nullptr_t &out);
		};

		template <>
		struct ImportType<void>
		{
			static const Symbol &symbol;
			static inline decltype(auto) expression() { return Common::Standard::Unit::expression(); }

			static bool TryLocalize(const SymbolicObject &obj, const InteropFlags &flags);
		};

		template <>
		struct ImportType<bool>
		{
			static const Symbol &symbol;
			static inline decltype(auto) expression() { return Common::Standard::Bool::expression(); }

			static SymbolicObject Symbolize(bool obj, const InteropFlags &flags);
			static bool TryLocalize(const SymbolicObject &obj, const InteropFlags &flags, bool &out);
		};

		template <>
		struct ImportType<int8_t>
		{
			static const Symbol &symbol;
			static inline decltype(auto) expression() { return Common::Standard::Int::Apply(8); }

			static SymbolicObject Symbolize(int8_t obj, const InteropFlags &flags);
			static bool TryLocalize(const SymbolicObject &obj, const InteropFlags &flags, int8_t &out);
		};

		template <>
		struct ImportType<int16_t>
		{
			static const Symbol &symbol;
			static inline decltype(auto) expression() { return Common::Standard::Int::Apply(16); }

			static SymbolicObject Symbolize(int16_t obj, const InteropFlags &flags);
			static bool TryLocalize(const SymbolicObject &obj, const InteropFlags &flags, int16_t &out);
		};

		template <>
		struct ImportType<int32_t>
		{
			static const Symbol &symbol;
			static inline decltype(auto) expression() { return Common::Standard::Int::Apply(32); }

			static SymbolicObject Symbolize(int32_t obj, const InteropFlags &flags);
			static bool TryLocalize(const SymbolicObject &obj, const InteropFlags &flags, int32_t &out);
		};

		template <>
		struct ImportType<int64_t>
		{
			static const Symbol &symbol;
			static inline decltype(auto) expression() { return Common::Standard::Int::Apply(64); }

			static SymbolicObject Symbolize(int64_t obj, const InteropFlags &flags);
			static bool TryLocalize(const SymbolicObject &obj, const InteropFlags &flags, int64_t &out);
		};

		template <>
		struct ImportType<uint8_t>
		{
			static const Symbol &symbol;
			static inline decltype(auto) expression() { return Common::Standard::UInt::Apply(8); }

			static SymbolicObject Symbolize(uint8_t obj, const InteropFlags &flags);
			static bool TryLocalize(const SymbolicObject &obj, const InteropFlags &flags, uint8_t &out);
		};

		template <>
		struct ImportType<uint16_t>
		{
			static const Symbol &symbol;
			static inline decltype(auto) expression() { return Common::Standard::UInt::Apply(16); }

			static SymbolicObject Symbolize(uint16_t obj, const InteropFlags &flags);
			static bool TryLocalize(const SymbolicObject &obj, const InteropFlags &flags, uint16_t &out);
		};

		template <>
		struct ImportType<uint32_t>
		{
			static const Symbol &symbol;
			static inline decltype(auto) expression() { return Common::Standard::UInt::Apply(32); }

			static SymbolicObject Symbolize(uint32_t obj, const InteropFlags &flags);
			static bool TryLocalize(const SymbolicObject &obj, const InteropFlags &flags, uint32_t &out);
		};

		template <>
		struct ImportType<uint64_t>
		{
			static const Symbol &symbol;
			static inline decltype(auto) expression() { return Common::Standard::UInt::Apply(64); }

			static SymbolicObject Symbolize(uint64_t obj, const InteropFlags &flags);
			static bool TryLocalize(const SymbolicObject &obj, const InteropFlags &flags, uint64_t &out);
		};

		template <>
		struct ImportType<float>
		{
			static const Symbol &symbol;
			static inline decltype(auto) expression() { return Common::Standard::Float::Apply(32); }

			static SymbolicObject Symbolize(float obj, const InteropFlags &flags);
			static bool TryLocalize(const SymbolicObject &obj, const InteropFlags &flags, float &out);
		};

		template <>
		struct ImportType<double>
		{
			static const Symbol &symbol;
			static inline decltype(auto) expression() { return Common::Standard::Float::Apply(64); }

			static SymbolicObject Symbolize(double obj, const InteropFlags &flags);
			static bool TryLocalize(const SymbolicObject &obj, const InteropFlags &flags, double &out);
		};

		extern template struct ImportType<std::monostate>;
		extern template struct ImportType<void>;
		extern template struct ImportType<bool>;
		extern template struct ImportType<int8_t>;
		extern template struct ImportType<int16_t>;
		extern template struct ImportType<int32_t>;
		extern template struct ImportType<int64_t>;
		extern template struct ImportType<uint8_t>;
		extern template struct ImportType<uint16_t>;
		extern template struct ImportType<uint32_t>;
		extern template struct ImportType<uint64_t>;
		extern template struct ImportType<float>;
		extern template struct ImportType<double>;
	}
	}
	}
}

#include "Unicorn/Core/Symbolic/SymbolicObject.hpp"

#endif
