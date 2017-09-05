#ifndef Unicorn_Core_Symbolic_Interface_hpp
#define Unicorn_Core_Symbolic_Interface_hpp

#include <limits>
#include <memory>
#include <vector>

#include <boost/uuid/uuid.hpp>

#include <Unicorn/Utils/Id.hpp>
#include <Unicorn/Utils/Text/utf.hpp>

namespace Unicorn
{
namespace Core
{
	class Runtime;

	namespace Symbolic
	{
		class SymbolRef;

		namespace detail
		{
			struct SymbolData;
		}

		class Interface :
			public std::enable_shared_from_this<Interface>
		{
			friend class Symbolic::SymbolRef;
			friend class Core::Runtime;

			public:
				Interface(const Utils::Id &id);
				Interface(Utils::Id &&id);
				Interface(boost::uuids::uuid &&uuid, Utils::Text::utf8 &&reverseDomainName);
				~Interface();
				Utils::Id GetId() const;
				Utils::Text::utf8 GetName() const;
				Symbolic::SymbolRef GetInterfaceSymbol();
			private:
				static const uint32_t MaxHalfIndex;

				boost::uuids::uuid mUuid;
				std::unique_ptr<std::vector<Symbolic::detail::SymbolData>> mMasterList;

				void Initialize(Utils::Text::utf8 &&name);
				Symbolic::SymbolRef GetSymbol(uint32_t symbolHalfIndex);
				const Symbolic::detail::SymbolData *GetSymbolData(uint32_t symbolHalfIndex) const;
				Symbolic::detail::SymbolData *GetSymbolData(uint32_t symbolHalfIndex);
				uint32_t CreateSymbol(uint32_t superSymbolIndex, Utils::Text::utf8 &&name);
		};

		inline constexpr uint32_t Interface::MaxHalfIndex = std::numeric_limits<uint32_t>::max();
	}
}
}

#include "SymbolRef.hpp"

#endif
