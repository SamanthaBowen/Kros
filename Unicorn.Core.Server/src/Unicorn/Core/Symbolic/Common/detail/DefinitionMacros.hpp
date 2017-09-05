#ifndef Unicorn_Core_Expressive_Common_detail_DefinitionMacros_hpp
#define Unicorn_Core_Expressive_Common_detail_DefinitionMacros_hpp

#define DEFINE_INTERFACE(symbolCppName, u0, u1, u2, u3, u4, u5, u6, u7, u8, u9, ua, ub, uc, ud, ue, uf, idRdn) \
	const std::shared_ptr<Unicorn::Core::Symbolic::Interface> & symbolCppName ::_getinterface() \
	{ \
		static const auto lcInterface = \
			make_shared<Unicorn::Core::Symbolic::Interface> \
			( \
				uuid({{u0, u1, u2, u3, u4, u5, u6, u7, u8, u9, ua, ub, uc, ud, ue, uf}}), \
				idRdn \
			); \
		return lcInterface; \
	} \
	const Unicorn::Core::Symbolic::SymbolRef & symbolCppName ::_getsymbol() \
	{ \
		static const auto lcSymbol = \
			_getinterface()->GetInterfaceSymbol(); \
		return lcSymbol; \
	}

#define DEFINE_MEMBER(container, memberCppName, memberCommonNameString) \
	const Unicorn::Core::Symbolic::SymbolRef & container :: memberCppName ::_getsymbol() \
	{ \
		static const auto lcSymbol = \
			container ::_getsymbol().CreateSubsymbol( memberCommonNameString ); \
		return lcSymbol; \
	}

#endif
