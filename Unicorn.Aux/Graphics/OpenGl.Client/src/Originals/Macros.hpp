#ifndef Unicorn_Aux_Graphics_OpenGl_Originals_Macros_hpp
#define Unicorn_Aux_Graphics_OpenGl_Originals_Macros_hpp

#define DECLARE_ORIGINAL_GL(name) extern decltype(gl ## name) *const name
#define DECLARE_ORIGINAL_GL_ARB(name) extern decltype(gl ## name ## ARB) *const name

#endif
