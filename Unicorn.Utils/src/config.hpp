#ifndef Unicorn_Utils_config_hpp
#define Unicorn_Utils_config_hpp

// HACK: Boost.Locale, sadly, relies on std::auto_ptr.
#define _LIBCPP_ENABLE_CXX17_REMOVED_AUTO_PTR

#include <Unicorn/Utils/Config/Vanilla.hpp>

#endif
