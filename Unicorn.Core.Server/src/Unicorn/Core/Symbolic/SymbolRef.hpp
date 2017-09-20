#ifndef Unicorn_Core_Symbolic_SymbolRef_hpp
#define Unicorn_Core_Symbolic_SymbolRef_hpp

#include <memory>
#include <vector>

#include <Unicorn/Utils/combined_hash.hpp>
#include <Unicorn/Utils/Macros/HashableMacros.hpp>
#include <Unicorn/Utils/Text/utf.hpp>

#include "Interface.hpp"

namespace Unicorn
{
namespace Core
{
	class Runtime;

	namespace Symbolic
	{
		class Interface;

		class SymbolRef
		{
			friend class Interface;
			friend class Core::Runtime;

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
				bool operator <(const SymbolRef &rhs) const;
				bool operator >(const SymbolRef &rhs) const;
				bool operator <=(const SymbolRef &rhs) const;
				bool operator >=(const SymbolRef &rhs) const;
				explicit operator bool() const;
				size_t hash_code() const;

				std::shared_ptr<Interface> GetInterface() const;
				SymbolRef GetSupersymbol() const;
				Utils::Text::utf8 GetName() const;
				Utils::Text::utf8 GetFullName() const;
				SymbolRef GetSubsymbol(const Utils::Text::utf8 &name) const;

				SymbolRef CreateSubsymbol(const Utils::Text::utf8 &name) const;
			private:
				SymbolRef(const std::shared_ptr<Interface> &interface, uint32_t halfIndex);

				std::shared_ptr<Interface> mInterface;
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

		inline bool SymbolRef::operator <(const SymbolRef &rhs) const
		{
			return (mInterface != rhs.mInterface) ?
				(mInterface->GetId() < rhs.mInterface->GetId()) : (mHalfIndex < rhs.mHalfIndex);
		}

		inline bool SymbolRef::operator >(const SymbolRef &rhs) const
		{
			return (mInterface != rhs.mInterface) ?
				(mInterface->GetId() > rhs.mInterface->GetId()) : (mHalfIndex > rhs.mHalfIndex);
		}

		inline bool SymbolRef::operator <=(const SymbolRef &rhs) const
		{
			return (mInterface != rhs.mInterface) ?
				(mInterface->GetId() < rhs.mInterface->GetId()) : (mHalfIndex <= rhs.mHalfIndex);
		}

		inline bool SymbolRef::operator >=(const SymbolRef &rhs) const
		{
			return (mInterface != rhs.mInterface) ?
				(mInterface->GetId() > rhs.mInterface->GetId()) : (mHalfIndex >= rhs.mHalfIndex);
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
