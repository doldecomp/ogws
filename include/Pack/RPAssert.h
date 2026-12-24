#ifndef RP_ASSERT_H
#define RP_ASSERT_H
#include <Pack/types_pack.h>

#include <Pack/RPConfig.h>

// These don't actually use EGG, but we don't have the RP handler implemented.
#include <egg/prim.h>

#if defined(RP_FEATURE_ASSERT)

//! Logs a message to the terminal
#define RP_PRINT(...) EGG_PRINT(__VA_ARGS__)

//! Displays an error and halts the program
#define RP_PANIC(...) RP_ASSERT_MSG(false, __VA_ARGS__)

//! Halts the program if the condition fails
#define RP_ASSERT(expr) EGG_ASSERT(expr)
//! Displays a message and halts the program if the condition fails
#define RP_ASSERT_MSG(expr, ...) EGG_ASSERT_MSG(expr, __VA_ARGS__)

//! Halts the program if the specified pointer is NULL
#define RP_NULL_ASSERT(expr) RP_ASSERT_MSG(expr != NULL, "Null pointer.")

#else

#define RP_PRINT(...) ((void)0)
#define RP_PANIC(...) ((void)0)
#define RP_ASSERT(...) ((void)0)
#define RP_ASSERT_MSG(...) ((void)0)
#define RP_NULL_ASSERT(...) ((void)0)

#endif

#endif
