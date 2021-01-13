#ifndef Kros_Core_Expressive_Common_detail_DefinitionMacros_hpp
#define Kros_Core_Expressive_Common_detail_DefinitionMacros_hpp

#define DEFINE_IMPORTED_INTERFACE(symbolCppName, idUuid, idRdn) \
	const std::shared_ptr<Kros::Core::Symbolic::Interface> & symbolCppName ::get_interface() \
	{ \
		static const auto lcInterface = \
			Kros::Core::CurrentContext::ImportInterface \
			( \
				Kros::Utils::Id(boost::uuids::uuid(idUuid), idRdn) \
			); \
		return lcInterface; \
	} \
	const Kros::Core::Symbolic::Symbol & symbolCppName ::get_symbol() \
	{ \
		static const auto lcSymbol = \
			get_interface()->GetInterfaceSymbol(); \
		return lcSymbol; \
	}

#define DEFINE_EXPORTED_INTERFACE(symbolCppName, idUuid, idRdn) \
	const std::shared_ptr<Kros::Core::Symbolic::Interface> & symbolCppName ::get_interface() \
	{ \
		static const auto lcInterface = \
			Kros::Core::CurrentContext::ExportInterface \
			( \
				Kros::Utils::Id(boost::uuids::uuid(idUuid), idRdn) \
			); \
		return lcInterface; \
	} \
	const Kros::Core::Symbolic::Symbol & symbolCppName ::get_symbol() \
	{ \
		static const auto lcSymbol = \
			get_interface()->GetInterfaceSymbol(); \
		return lcSymbol; \
	}

#define DEFINE_MEMBER(container, memberCppName, memberCommonNameString) \
	const Kros::Core::Symbolic::Symbol & container :: memberCppName ::get_symbol() \
	{ \
		static const auto lcSymbol = \
			container ::get_symbol().GetOrCreateSubsymbol( memberCommonNameString ); \
		return lcSymbol; \
	}

#endif
