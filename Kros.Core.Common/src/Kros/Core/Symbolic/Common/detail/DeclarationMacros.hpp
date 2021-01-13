#ifndef Kros_Core_Expressive_Common_detail_DeclarationMacros_hpp
#define Kros_Core_Expressive_Common_detail_DeclarationMacros_hpp

#define DECLARE_INTERFACE(interfaceCppName) \
	namespace interfaceCppName \
	{ \
		const std::shared_ptr<Interface> &get_interface(); \
		const Kros::Core::Symbolic::Symbol &get_symbol(); \
		static const std::shared_ptr<Interface> &interface = get_interface(); \
		static const Kros::Core::Symbolic::Symbol &symbol = get_symbol(); \
		inline Expressions::Access expression() \
		{ \
			return Symbolic::Expressions::Access(Expressions::Root(), symbol); \
		} \
	} \
	namespace interfaceCppName

#define DECLARE_INTERFACE_WITHOUT_INLINE_EXPRESSION(interfaceCppName) \
	namespace interfaceCppName \
	{ \
		const std::shared_ptr<Interface> &get_interface(); \
		const Kros::Core::Symbolic::Symbol &get_symbol(); \
		static const std::shared_ptr<Interface> &interface = get_interface(); \
		static const Kros::Core::Symbolic::Symbol &symbol = get_symbol(); \
		Expressions::Access expression(); \
	} \
	namespace interfaceCppName

#define DEFINE_INTERFACE_EXPRESSION(interfaceCpp) \
	inline Kros::Core::Symbolic::Expressions::Access interfaceCpp ::expression() \
	{ \
		return Kros::Core::Symbolic::Expressions::Access(Kros::Core::Symbolic::Expressions::Root(), symbol); \
	}

#define DECLARE_SYMBOL(symbolCppName) \
	namespace symbolCppName \
	{ \
		const Kros::Core::Symbolic::Symbol &get_symbol(); \
		static const Kros::Core::Symbolic::Symbol &symbol = get_symbol(); \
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

#define DECLARE_GLOBAL_MEMBER_WITHOUT_INLINE_EXPRESSION(container, memberCppName) \
	DECLARE_SYMBOL(memberCppName) \
	namespace memberCppName \
	{ \
		Symbolic::Expressions::Access expression(); \
	}

#define DEFINE_GLOBAL_MEMBER_EXPRESSION(container, memberCppName) \
	inline Kros::Core::Symbolic::Expressions::Access container :: memberCppName ::expression() \
	{ \
		return Kros::Core::Symbolic::Expressions::Access(container ::expression(), symbol); \
	}

#define DECLARE_GLOBAL_NAMESPACE(container, memberCppName) \
	DECLARE_GLOBAL_MEMBER(container, memberCppName) \
	namespace memberCppName

#define DECLARE_GLOBAL_NAMESPACE_WITHOUT_INLINE_EXPRESSION(container, memberCppName) \
	DECLARE_GLOBAL_MEMBER_WITHOUT_INLINE_EXPRESSION(container, memberCppName) \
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

#define DECLARE_GLOBAL_BINARY_OPERATOR_WITHOUT_INLINES(container, memberCppName) \
	DECLARE_GLOBAL_NAMESPACE_WITHOUT_INLINE_EXPRESSION(container, memberCppName) \
	{ \
		Expressions::Apply Apply(Expressions::Expression &&left, Expressions::Expression &&right); \
	}

#define DEFINE_GLOBAL_BINARY_OPERATOR_INLINES(container, memberCppName) \
	DEFINE_GLOBAL_MEMBER_EXPRESSION(container, memberCppName); \
	inline Kros::Core::Symbolic::Expressions::Apply container :: memberCppName ::Apply \
	(Kros::Core::Symbolic::Expressions::Expression &&left, Kros::Core::Symbolic::Expressions::Expression &&right) \
	{ \
		return Kros::Core::Symbolic::Expressions::Apply(Kros::Core::Symbolic::Expressions::Apply(expression(), left), right); \
	}

#endif
