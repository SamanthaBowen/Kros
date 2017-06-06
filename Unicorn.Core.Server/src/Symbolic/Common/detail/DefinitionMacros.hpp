#ifndef Unicorn_Core_Expressive_Common_detail_DefinitionMacros_hpp
#define Unicorn_Core_Expressive_Common_detail_DefinitionMacros_hpp

#define DEFINE_INTERFACE(symbolCppName, u0, u1, u2, u3, u4, u5, u6, u7, u8, u9, ua, ub, uc, ud, ue, uf, idRdn) \
	const std::shared_ptr<Unicorn::Core::Interface> &symbolCppName ::_getsymbol() \
	{ \
		static const std::shared_ptr<Unicorn::Core::Interface> lcSymbol = \
			make_shared<Unicorn::Core::Interface> \
			( \
				uuid({{u0, u1, u2, u3, u4, u5, u6, u7, u8, u9, ua, ub, uc, ud, ue, uf}}), \
				idRdn \
			); \
		return lcSymbol; \
	}

#define DEFINE_MEMBER(container, memberCppName, memberCommonNameString) \
	const std::shared_ptr<Unicorn::Core::Symbolic::Symbol> &container::memberCppName::_getsymbol() \
	{ \
		static const std::shared_ptr<Unicorn::Core::Symbolic::Symbol> lcSymbol = \
			container ::_getsymbol()->CreateSubsymbol( memberCommonNameString ); \
		return lcSymbol; \
	}

#endif
