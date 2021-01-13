#ifndef Unicorn_Core_Symbolic_Symbol_hpp
#define Unicorn_Core_Symbolic_Symbol_hpp

#include <memory>
#include <vector>

#include <Unicorn/Utils/Hash/hash.hpp>
#include <Unicorn/Utils/Macros/HashableMacros.hpp>
#include <Unicorn/Utils/Text/utf.hpp>

#include "Interface.hpp"
#include "Exceptions/SymbolNotFound.hpp"

namespace Unicorn
{
namespace Core
{
	class Context;
	class Runtime;

	namespace Symbolic
	{
		class Symbol;
	}

	namespace CurrentContext
	{
		uint64_t GetSymbolIndex(Symbolic::Symbol symbol);
	}

	namespace Symbolic
	{
		class Interface;

		class Symbol
		{
			friend class Symbolic::Interface;
			friend class Core::Context;
			friend class Core::Runtime;

			friend uint64_t CurrentContext::GetSymbolIndex(Symbolic::Symbol symbol);

			public:
				inline Symbol() :
					Symbol(nullptr)
				{
				}

				inline Symbol(std::nullptr_t np) :
					mInterface(np),
					mHalfIndex(Interface::MaxHalfIndex)
				{
				}

				bool operator ==(const Symbol &rhs) const;
				bool operator !=(const Symbol &rhs) const;
				bool operator <(const Symbol &rhs) const;
				bool operator >(const Symbol &rhs) const;
				bool operator <=(const Symbol &rhs) const;
				bool operator >=(const Symbol &rhs) const;
				explicit operator bool() const;
				size_t hash_code() const;

				std::shared_ptr<Interface> GetInterface() const;
				Symbol GetSupersymbol() const;
				Utils::Text::utf8 GetName() const;
				Utils::Text::utf8 GetFullName() const;

				Symbol GetSubsymbol(const Utils::Text::utf8 &name) const;
				Symbol GetOrCreateSubsymbol(const Utils::Text::utf8 &name) const;
			private:
				Symbol(const std::shared_ptr<Interface> &interface, uint32_t halfIndex);

				std::shared_ptr<Interface> mInterface;
				uint32_t mHalfIndex;
		};

		inline bool Symbol::operator ==(const Symbol &rhs) const
		{
			return
				(mInterface == rhs.mInterface) &&
				(mHalfIndex == rhs.mHalfIndex);
		}

		inline bool Symbol::operator !=(const Symbol &rhs) const
		{
			return
				(mInterface != rhs.mInterface) ||
				(mHalfIndex != rhs.mHalfIndex);
		}

		inline bool Symbol::operator <(const Symbol &rhs) const
		{
			return (mInterface != rhs.mInterface) ?
				(mInterface->GetId() < rhs.mInterface->GetId()) : (mHalfIndex < rhs.mHalfIndex);
		}

		inline bool Symbol::operator >(const Symbol &rhs) const
		{
			return (mInterface != rhs.mInterface) ?
				(mInterface->GetId() > rhs.mInterface->GetId()) : (mHalfIndex > rhs.mHalfIndex);
		}

		inline bool Symbol::operator <=(const Symbol &rhs) const
		{
			return (mInterface != rhs.mInterface) ?
				(mInterface->GetId() < rhs.mInterface->GetId()) : (mHalfIndex <= rhs.mHalfIndex);
		}

		inline bool Symbol::operator >=(const Symbol &rhs) const
		{
			return (mInterface != rhs.mInterface) ?
				(mInterface->GetId() > rhs.mInterface->GetId()) : (mHalfIndex >= rhs.mHalfIndex);
		}

		inline Symbol::operator bool() const
		{
			return mHalfIndex != Interface::MaxHalfIndex;
		}

		inline size_t Symbol::hash_code() const
		{
			return Unicorn::Utils::combined_hash(mInterface, mHalfIndex);
		}
	}
}
}

namespace std
{
	template<>
	struct hash<Unicorn::Core::Symbolic::Symbol>
	{
		std::size_t operator()(const Unicorn::Core::Symbolic::Symbol &obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
