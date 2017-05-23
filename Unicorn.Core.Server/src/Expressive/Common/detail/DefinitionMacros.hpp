#ifndef Unicorn_Core_Expressive_Common_detail_DefinitionMacros_hpp
#define Unicorn_Core_Expressive_Common_detail_DefinitionMacros_hpp

#define DEFINE_MEMBER(container, memberCppName, memberCommonNameString) \
	const shared_ptr<Unicorn::Core::Expressive::Symbol> container :: memberCppName ::symbol = \
		container ::symbol->CreateSubsymbol( memberCommonNameString );

#endif
