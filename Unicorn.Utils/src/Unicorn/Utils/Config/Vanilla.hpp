#ifndef Unicorn_Utils_Config_config_hpp
#define Unicorn_Utils_Config_config_hpp

#include <utility>

// Setup Up Config Info
#ifdef _LIBCPP_VERSION
#define UNICORN_USING_LIBCPP true
#else
#define UNICORN_USING_LIBCPP false
#endif

// Boost
#if UNICORN_USING_LIBCPP
#define BOOST_NO_AUTO_PTR
#endif

#endif
