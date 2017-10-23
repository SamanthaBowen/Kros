#ifndef Unicorn_Core_Expressive_Common_detail_DefinitionMacros_hpp
#define Unicorn_Core_Expressive_Common_detail_DefinitionMacros_hpp

#define DEFINE_IMPORTED_INTERFACE(symbolCppName, idUuid, idRdn) \
	const std::shared_ptr<Unicorn::Core::Symbolic::Interface> & symbolCppName ::get_interface() \
	{ \
		static const auto lcInterface = \
			Unicorn::Core::CurrentContext::ImportInterface \
			( \
				Unicorn::Utils::Id(boost::uuids::uuid(idUuid), idRdn) \
			); \
		return lcInterface; \
	} \
	const Unicorn::Core::Symbolic::Symbol & symbolCppName ::get_symbol() \
	{ \
		static const auto lcSymbol = \
			get_interface()->GetInterfaceSymbol(); \
		return lcSymbol; \
	}

#define DEFINE_EXPORTED_INTERFACE(symbolCppName, idUuid, idRdn) \
	const std::shared_ptr<Unicorn::Core::Symbolic::Interface> & symbolCppName ::get_interface() \
	{ \
		static const auto lcInterface = \
			Unicorn::Core::CurrentContext::ExportInterface \
			( \
				Unicorn::Utils::Id(boost::uuids::uuid(idUuid), idRdn) \
			); \
		return lcInterface; \
	} \
	const Unicorn::Core::Symbolic::Symbol & symbolCppName ::get_symbol() \
	{ \
		static const auto lcSymbol = \
			get_interface()->GetInterfaceSymbol(); \
		return lcSymbol; \
	}

#define DEFINE_MEMBER(container, memberCppName, memberCommonNameString) \
	const Unicorn::Core::Symbolic::Symbol & container :: memberCppName ::get_symbol() \
	{ \
		static const auto lcSymbol = \
			container ::get_symbol().GetOrCreateSubsymbol( memberCommonNameString ); \
		return lcSymbol; \
	}

#endif
