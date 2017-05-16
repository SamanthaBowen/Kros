#ifndef Unicorn_Utils_CloneableMacros_hpp
#define Unicorn_Utils_CloneableMacros_hpp

#define DECLARE_CLONE_OVERRIDES(base, x) \
	virtual x *clone() const override; \
	virtual x *move_clone() override; \
	virtual std::shared_ptr< base > clone_shared() const override; \
	virtual std::shared_ptr< base > move_clone_shared() override

#define DEFINE_CLONE_OVERRIDES(base, x) \
	x * x :: clone() const \
	{ \
		return new x (*this); \
	} \
	x * x :: move_clone() \
	{ \
		return new x (std::move(*this)); \
	} \
	std::shared_ptr< base > x :: clone_shared() const \
	{ \
		return std::make_shared< x >(*this); \
	} \
	std::shared_ptr< base > x :: move_clone_shared() \
	{ \
		return std::make_shared< x >(std::move(*this)); \
	} \
	void SemicolonRequirement()

#define DECLARE_AND_DEFINE_CLONE_OVERRIDES(base, x) \
	virtual x *clone() const override \
	{ \
		return new x (*this); \
	} \
	virtual x *move_clone() override \
	{ \
		return new x (std::move(*this)); \
	} \
	virtual std::shared_ptr< base > clone_shared() const override \
	{ \
		return std::make_shared< x >(*this); \
	} \
	virtual std::shared_ptr< base > move_clone_shared() override \
	{ \
		return std::make_shared< x >(std::move(*this)); \
	} \
	void SemicolonRequirement()

#endif
