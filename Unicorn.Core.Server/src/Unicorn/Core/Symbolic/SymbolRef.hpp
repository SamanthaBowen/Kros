#ifndef Unicorn_Core_Symbolic_SymbolRef_hpp
#define Unicorn_Core_Symbolic_SymbolRef_hpp

#include <memory>
#include <vector>

#include <Unicorn/Utils/combined_hash.hpp>
#include <Unicorn/Utils/Macros/HashableMacros.hpp>
#include <Unicorn/Utils/Text/utf.hpp>

#include "Unicorn/Core/Interface.hpp"

namespace Unicorn
{
namespace Core
{
	class Context;
	class Interface;

	namespace Symbolic
	{
		class Symbol;

		class SymbolRef
		{
			friend class Core::Context;
			friend class Core::Interface;

			public:
				inline SymbolRef() :
					SymbolRef(nullptr)
				{
				}

				inline SymbolRef(std::nullptr_t np) :
					mInterface(np),
					mHalfIndex(Interface::MaxHalfIndex)
				{
				}

				bool operator ==(const SymbolRef &rhs) const;
				bool operator !=(const SymbolRef &rhs) const;
				explicit operator bool() const;
				size_t hash_code() const;

				std::shared_ptr<Core::Interface> GetInterface() const;
				SymbolRef GetSupersymbol() const;
				Utils::Text::utf8 GetName() const;
				Utils::Text::utf8 GetFullName() const;
				SymbolRef GetSubsymbol(const Utils::Text::utf8 &name) const;

				SymbolRef CreateSubsymbol(const Utils::Text::utf8 &name) const;
			private:
				SymbolRef(const std::shared_ptr<Core::Interface> &interface, uint32_t halfIndex);

				std::shared_ptr<Core::Interface> mInterface;
				uint32_t mHalfIndex;
		};

		inline bool SymbolRef::operator ==(const SymbolRef &rhs) const
		{
			return
				(mInterface == rhs.mInterface) &&
				(mHalfIndex == rhs.mHalfIndex);
		}

		inline bool SymbolRef::operator !=(const SymbolRef &rhs) const
		{
			return
				(mInterface != rhs.mInterface) ||
				(mHalfIndex != rhs.mHalfIndex);
		}

		inline SymbolRef::operator bool() const
		{
			return mHalfIndex != Interface::MaxHalfIndex;
		}

		inline size_t SymbolRef::hash_code() const
		{
			return Unicorn::Utils::combined_hash(mInterface, mHalfIndex);
		}
	}
}
}

namespace std
{
	template<>
	struct hash<Unicorn::Core::Symbolic::SymbolRef>
	{
		std::size_t operator()(const Unicorn::Core::Symbolic::SymbolRef &obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
