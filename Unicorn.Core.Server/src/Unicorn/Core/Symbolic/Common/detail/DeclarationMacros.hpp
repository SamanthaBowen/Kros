#ifndef Unicorn_Core_Expressive_Common_detail_DeclarationMacros_hpp
#define Unicorn_Core_Expressive_Common_detail_DeclarationMacros_hpp

#define DECLARE_INTERFACE(interfaceCppName) \
	namespace interfaceCppName \
	{ \
		const std::shared_ptr<Interface> &_getinterface(); \
		const Unicorn::Core::Symbolic::SymbolRef &_getsymbol(); \
		static const std::shared_ptr<Interface> &interface = _getinterface(); \
		static const Unicorn::Core::Symbolic::SymbolRef &symbol = _getsymbol(); \
		inline Expressions::Access expression() \
		{ \
			return Symbolic::Expressions::Access(Expressions::Root(), symbol); \
		} \
	} \
	namespace interfaceCppName

#define DECLARE_SYMBOL(symbolCppName) \
	namespace symbolCppName \
	{ \
		const Unicorn::Core::Symbolic::SymbolRef &_getsymbol(); \
		static const Unicorn::Core::Symbolic::SymbolRef &symbol = _getsymbol(); \
	}

#define DECLARE_GLOBAL_MEMBER(container, memberCppName) \
	DECLARE_SYMBOL(memberCppName) \
	namespace memberCppName \
	{ \
		inline Symbolic::Expressions::Access expression() \
		{ \
			return Symbolic::Expressions::Access(container ::expression(), symbol); \
		} \
	}

#define DECLARE_GLOBAL_NAMESPACE(container, memberCppName) \
	DECLARE_GLOBAL_MEMBER(container, memberCppName) \
	namespace memberCppName

#define DECLARE_STANDARD_GLOBAL_NAMESPACE(memberCppName) \
	DECLARE_GLOBAL_NAMESPACE(Standard, memberCppName)

#define DECLARE_FIELD(x) \
	DECLARE_SYMBOL(x)

#define DECLARE_GLOBAL_UNARY_OPERATOR(container, memberCppName) \
	DECLARE_GLOBAL_NAMESPACE(container, memberCppName) \
	{ \
		inline Expressions::Apply Apply(Expressions::Expression &&un) \
		{ \
			return Expressions::Apply(expression(), un); \
		} \
	}

#define DECLARE_GLOBAL_BINARY_OPERATOR(container, memberCppName) \
	DECLARE_GLOBAL_NAMESPACE(container, memberCppName) \
	{ \
		inline Expressions::Apply Apply(Expressions::Expression &&left, Expressions::Expression &&right) \
		{ \
			return Expressions::Apply(Expressions::Apply(expression(), left), right); \
		} \
	}

#endif
