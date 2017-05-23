#ifndef Unicorn_Core_Expressive_Common_detail_DeclarationMacros_hpp
#define Unicorn_Core_Expressive_Common_detail_DeclarationMacros_hpp

#define DECLARE_GLOBAL_MEMBER(container, memberCppName) \
	namespace memberCppName \
	{ \
		extern const std::shared_ptr<Unicorn::Core::Expressive::Symbol> symbol; \
		\
		inline Access expression() \
		{ \
			return container ::expression().Acs(symbol); \
		} \
	}

#define DECLARE_GLOBAL_NAMESPACE(container, memberCppName) \
	DECLARE_GLOBAL_MEMBER(container, memberCppName) \
	namespace memberCppName

#define DECLARE_STANDARD_GLOBAL_NAMESPACE(memberCppName) \
	DECLARE_GLOBAL_NAMESPACE(Standard, memberCppName)

#define DECLARE_FIELD(x) \
	namespace x \
	{ \
		extern const std::shared_ptr<Unicorn::Core::Expressive::Symbol> symbol; \
	}

#endif
