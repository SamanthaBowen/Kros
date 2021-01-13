#ifndef Kros_Utils_Config_config_hpp
#define Kros_Utils_Config_config_hpp

#include <utility>

// Setup Up Config Info
#ifdef _LIBCPP_VERSION
#define KROS_USING_LIBCPP true
#else
#define KROS_USING_LIBCPP false
#endif

#if __cplusplus >= 201703L
#define KROS_USING_CPP_LEAST2017
#endif

// Boost
#if KROS_USING_LIBCPP
#define BOOST_NO_AUTO_PTR
#endif

#endif
