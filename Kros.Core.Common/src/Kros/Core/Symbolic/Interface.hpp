#ifndef Unicorn_Core_Symbolic_Interface_hpp
#define Unicorn_Core_Symbolic_Interface_hpp

#include <limits>
#include <memory>
#include <vector>

#include <boost/container/vector.hpp>
#include <boost/uuid/uuid.hpp>

#include <Unicorn/Utils/Id.hpp>
#include <Unicorn/Utils/Text/utf.hpp>

namespace Unicorn
{
namespace Core
{
	class Context;
	class Domain;
	class Runtime;

	namespace Symbolic
	{
		class Interface;
		class Symbol;
	}

	namespace CurrentContext
	{
		Symbolic::Symbol GetSymbol(uint64_t index);
		std::shared_ptr<Symbolic::Interface> ImportInterface(const Utils::Id &id);
		std::shared_ptr<Symbolic::Interface> ExportInterface(const Utils::Id &id);
	}

	namespace Symbolic
	{
		namespace detail
		{
			struct SymbolData;
		}

		class Interface :
			public std::enable_shared_from_this<Interface>
		{
			friend class Symbolic::Symbol;
			friend class Core::Context;
			friend class Core::Domain;
			friend class Core::Runtime;

			friend Symbol CurrentContext::GetSymbol(uint64_t index);
			friend std::shared_ptr<Interface> CurrentContext::ImportInterface(const Utils::Id &id);
			friend std::shared_ptr<Interface> CurrentContext::ExportInterface(const Utils::Id &id);

			public:
				~Interface();
				Utils::Id GetId() const;
				Utils::Text::utf8 GetName() const;
				Symbolic::Symbol GetInterfaceSymbol();
			private:
				static constexpr const uint32_t MaxHalfIndex = std::numeric_limits<uint32_t>::max();

				boost::uuids::uuid mUuid;
				boost::container::vector<Symbolic::detail::SymbolData> mMasterList;
				const bool mExporting;

				Interface(const Utils::Id &id, bool exporting);
				Interface(Utils::Id &&id, bool exporting);
				Interface(boost::uuids::uuid &&uuid, Utils::Text::utf8 &&reverseDomainName, bool exporting);

				void Initialize(Utils::Text::utf8 &&name);
				Symbolic::Symbol GetSymbol(uint32_t symbolHalfIndex);
				const Symbolic::detail::SymbolData *GetSymbolData(uint32_t symbolHalfIndex) const;
				Symbolic::detail::SymbolData *GetSymbolData(uint32_t symbolHalfIndex);
				uint32_t CreateSymbol(uint32_t supersymbolIndex, Utils::Text::utf8 &&name);
				void SetSymbol(uint32_t supersymbolIndex, Utils::Text::utf8 &&name, uint32_t symbolHalfIndex);
		};
	}
}
}

#include "Symbol.hpp"

#endif
