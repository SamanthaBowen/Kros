#ifndef Unicorn_Utils_EquatableMacros_hpp
#define Unicorn_Utils_EquatableMacros_hpp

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
