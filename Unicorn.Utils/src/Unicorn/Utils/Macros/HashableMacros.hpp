#ifndef Unicorn_Utils_Macros_HashableMacros_hpp
#define Unicorn_Utils_Macros_HashableMacros_hpp

/*!
	\brief Declare and define a specialization of std::hash that calls the member function hash_code.

	This must be used in a global scope.
	This should be used in a header file.

	\param x The type to specialize for.
*/
#define DECLARE_AND_DEFINE_STD_HASH(x) \
	namespace std \
	{ \
		template<> \
		struct hash< x > \
		{ \
			std::size_t operator()(const x &obj) const \
			{ \
				return obj.hash_code(); \
			} \
		}; \
	} \
	struct SemicolonRequirement

#endif
