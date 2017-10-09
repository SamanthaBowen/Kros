#ifndef Unicorn_Core_Expressive_Common_detail_DefinitionMacros_hpp
#define Unicorn_Core_Expressive_Common_detail_DefinitionMacros_hpp

#define DEFINE_IMPORTED_INTERFACE(symbolCppName, idUuid, idRdn) \
	const std::shared_ptr<Unicorn::Core::Symbolic::Interface> & symbolCppName ::_getinterface() \
	{ \
		static const auto lcInterface = \
			Unicorn::Core::CurrentContext::ImportInterface \
			( \
				Unicorn::Utils::Id(boost::uuids::uuid(idUuid), idRdn) \
			); \
		return lcInterface; \
	} \
	const Unicorn::Core::Symbolic::Symbol & symbolCppName ::_getsymbol() \
	{ \
		static const auto lcSymbol = \
			_getinterface()->GetInterfaceSymbol(); \
		return lcSymbol; \
	}

#define DEFINE_EXPORTED_INTERFACE(symbolCppName, idUuid, idRdn) \
	const std::shared_ptr<Unicorn::Core::Symbolic::Interface> & symbolCppName ::_getinterface() \
	{ \
		static const auto lcInterface = \
			Unicorn::Core::CurrentContext::ExportInterface \
			( \
				Unicorn::Utils::Id(boost::uuids::uuid(idUuid), idRdn) \
			); \
		return lcInterface; \
	} \
	const Unicorn::Core::Symbolic::Symbol & symbolCppName ::_getsymbol() \
	{ \
		static const auto lcSymbol = \
			_getinterface()->GetInterfaceSymbol(); \
		return lcSymbol; \
	}

#define DEFINE_MEMBER(container, memberCppName, memberCommonNameString) \
	const Unicorn::Core::Symbolic::Symbol & container :: memberCppName ::_getsymbol() \
	{ \
		static const auto lcSymbol = \
			container ::_getsymbol().GetOrCreateSubsymbol( memberCommonNameString ); \
		return lcSymbol; \
	}

#endif
