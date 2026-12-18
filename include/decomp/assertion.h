/**
 * Non-intrusive assertion macros for matching decomp
 *
 * References:
 * https://github.com/pfultz2/Cloak/wiki/C-Preprocessor-tricks,-tips,-and-idioms
 * http://jhnet.co.uk/articles/cpp_magic
 */

#ifndef DECOMP_ASSERTION_H
#define DECOMP_ASSERTION_H

// clang-format off
//
// >> Description <<
//
// The DECOMP_ASSERT provides a way for matching builds to force arbitrary line numbers,
// without needing intrusive changes, such as "_LINE" variations of every assertion macro.
//
// If a specific line number is desired, use the LINE(no) macro to force it.
// This macro must be the first argument of the assertion to be recognized.
//
// Additionally, the LINES(...) macro provided in this header allows for a single assertion
// to take different line numbers based on the build configuration.
//
// In nonmatching builds, the LINE family of macros is ignored for accuracy.
// DECOMP_ASSERT will instead provide the true source location.
//
// DECOMP_ASSERT_SIMPLE is provided for cases where stringitization of the assert condition is important.
// Forwarding to this macro allows callers to wrap conditions in STREXPR to prevent unintentional macro expansion.
//
// >> Parameters <<
//
// The 'assert_impl' parameter is the name of the assertion implementation (a function-like macro).
//
// When using DECOMP_ASSERT, it must be a function-like macro that accepts at least the following parameters: (file, line, ...).
//   - file:     The name of the source file where the macro was expanded.
//
//   - line:     The location in the source file where the macro was expanded.
//               The LINE/LINES macros are provided to override this value.
//
//   - ...:      Any variadic arguments provided at the invocation.
//
// When using DECOMP_ASSERT_SIMPLE, it must be a function-like macro that accepts at least the following parameters: (file, line, strexpr, expr).
//   - file:     The name of the source file where the macro was expanded.
//
//   - line:     The location in the source file where the macro was expanded.
//               The LINE/LINES macros are provided to override this value.
//
//   - strexpr:  The assert condition, stringitized.
//
//   - expr:     The assert condition.
//
// The 'lines_impl' parameter is the name of the line tuple evaluator.
// It must be a function-like macro that accepts multiple line numbers.
// It is responsible for picking the correct line number, often based on the build configuration.
//
// For code where this feature should be disabled, specify FORCE_LINES_ERROR.
// Doing so will cause LINES(...) to produce a syntax error.
//
// >> DECOMP_ASSERT Example <<
//
//     // keep DECOMP_ASSERT on the same line to stay accurate in non-matching builds!
//     #define MY_ASSERT_MSG(...) DECOMP_ASSERT(MY_ASSERT_MSG_IMPL, MY_LINES, __VA_ARGS__)
//
//     #define MY_ASSERT_MSG_IMPL(file, line, expr, msg, ...)
//         if (!(expr)) { Panic(msg, __VA_ARGS__); }
//
// >> DECOMP_ASSERT_SIMPLE Example <<
//
//     // keep DECOMP_ASSERT_SIMPLE on the same line to stay accurate in non-matching builds!
//     #define MY_ASSERT(...) DECOMP_ASSERT_SIMPLE(MY_ASSERT_IMPL, MY_LINES, __VA_ARGS__)
//
//     #define MY_ASSERT_IMPL(file, line, strexpr, expr)
//         if (!(expr)) { Panic("Assertion failed: %s", strexpr); }
//
//     // choose Rev 1 line number for this build
//     #define MY_LINES(rev0, rev1) rev1
//
//     MY_ASSERT(LINE(123), num > 0) expands to:
//         MY_ASSERT_IMPL("code.cpp", 123, "num > 0", num > 0)
//
//     // STREXPR() helps preserve macros that would otherwise get expanded
//     MY_ASSERT(LINE(123), STREXPR(ptr != NULL)) expands to:
//         MY_ASSERT_IMPL("code.cpp", 123, "ptr != NULL", ptr != 0)
//
// clang-format on

/******************************************************************************
 *
 * Public macros
 *
 ******************************************************************************/

// clang-format off
/**
 * @brief Performs a runtime assertion
 * @note Invokes assert_impl with the following arguments: (file, line, __VA_ARGS__).
 */
// The formatting looks weird, but we need to get the correct source location!
#define DECOMP_ASSERT(assert_impl, lines_impl, ...) AA_FWD(assert_impl, AA_EVAL_ARGS(__LINE__, lines_impl, __VA_ARGS__))
// clang-format on

// clang-format off
/**
 * @brief Performs a runtime assertion (for "simple" macros expecting only a single argument)
 * @details This macro allows transparent use of STREXPR to avoid unintentional macro expansion.
 * @note Invokes assert_impl with the following arguments: (file, line, strexpr, expr).
 */
// The formatting looks weird, but we need to get the correct source location!
#define DECOMP_ASSERT_SIMPLE(assert_impl, lines_impl, ...) AA_FWD(assert_impl, AA_FWD(AA_EVAL_STREXPR, AA_EVAL_ARGS(__LINE__, lines_impl, __VA_ARGS__)))
// clang-format on

/**
 * @brief Forces a specific source line number in an assertion
 * @note This macro must come first in the DECOMP_ASSERT argument list.
 */
#define LINE(no) (AA_LINE, no)

/**
 * @brief Forces a specific source line number tuple in an assertion
 * @note This macro must come first in the DECOMP_ASSERT argument list.
 * @note You will need to define the appropriate *_LINES handler macro.
 */
#define LINES(no1, ...) (AA_LINES, (no1, __VA_ARGS__))

/**
 * @brief Avoids early macro expansion before stringitization
 * @note This macro must come after LINE macros in the argument list, if any.
 */
#define STREXPR(...) #__VA_ARGS__, __VA_ARGS__

/**
 * @brief Dummy macro available for when line number tuples are not supported
 */
#define FORCE_LINES_ERROR(...) ~

/******************************************************************************
 *
 * Utility macros
 *
 ******************************************************************************/

/**
 * @brief Stringitizes a token
 * @details Macro expansion is often required, so the argument is forwarded.
 */
#define AA_STR(x) AA_STR_IMPL(x)
#define AA_STR_IMPL(x) #x

/**
 * @brief Concatenates two tokens
 * @details Macro expansion is often required, so the arguments are forwarded.
 */
#define AA_CAT(first, second) AA_CAT_IMPL(first, second)
#define AA_CAT_IMPL(first, second) first##second

/**
 * @brief Invokes the specified macro after an expansion pass
 */
#define AA_FWD(macro, tuple) macro tuple

/**
 * @brief Grabs the specified variadic argument
 * @note Dummy arguments make sure the argument list is always large enough.
 */
#define AA_1ST_IMPL(first, ...) first
#define AA_1ST(...) AA_1ST_IMPL(__VA_ARGS__, ~)
#define AA_2ND_IMPL(first, second, ...) second
#define AA_2ND(...) AA_2ND_IMPL(__VA_ARGS__, ~, ~)

/**
 * @brief Counts the number of variadic arguments
 * @note Assumes the list's size is between 1 and 5.
 */
#define AA_NARGS(...) AA_NARGS_IMPL(__VA_ARGS__, 5, 4, 3, 2, 1, ~)
#define AA_NARGS_IMPL(p1, p2, p3, p4, p5, count, ...) count

/**
 * @brief Pattern matching primitives
 * @details AA_BOOL can be used to evaluate boolean logic, where TRUE cases
 * should expand to two tokens (AA_PROBE()).
 *
 * @note The '~' token is chosen specifically to help catch usage errors.
 */
#define AA_PROBE(...) ~, 1,
#define AA_BOOL(...) AA_2ND(__VA_ARGS__, 0, )

/**
 * @brief Tests whether the input argument is surrounded by parentheses
 * @details An argument beginning with parentheses will invoke AA_PROBE.
 */
#define AA_IS_IN_PARENS(x) AA_BOOL(AA_PROBE x)

/******************************************************************************
 *
 * Assertion implementation details
 *
 ******************************************************************************/

/**
 * @brief Inserts a stringitized version of the assert condition
 *
 * This macro evaluates to (file, line, str, expr).
 * When STREXPR is provided to DECOMP_ASSERT_SIMPLE, its string overrides #expr.
 */
// clang-format off
#define AA_EVAL_STREXPR(file, line, ...) AA_CAT(AA_EVAL_STREXPR_, AA_NARGS(__VA_ARGS__))(file, line, __VA_ARGS__)
#define AA_EVAL_STREXPR_1(file, line, expr) (file, line, AA_STR(expr), expr)
#define AA_EVAL_STREXPR_2(file, line, str, expr) (file, line, str, expr)
// clang-format on

/**
 * @brief Evaluates the specified tuple of assertion arguments
 *
 * This macro evaluates to: (file, line, params...).
 * The assertion parameters preserve their original order.
 *
 * If the first argument is not LINE/LINES, this macro uses __LINE__.
 * Otherwise, this macro uses the hardcoded line number.
 */
// clang-format off
#define AA_EVAL_ARGS(real_line, lines_impl, ...) AA_CAT(AA_EVAL_ARGS_, AA_IS_TAG(AA_1ST(__VA_ARGS__)))(real_line, lines_impl, __VA_ARGS__)
#define AA_EVAL_ARGS_0(real_line, lines_impl, ...) (__FILE__, real_line, __VA_ARGS__)                                        /* Not a tag, use the real source location */
#define AA_EVAL_ARGS_1(real_line, lines_impl, first, ...) (__FILE__, AA_EVAL_TAG(lines_impl, real_line, first), __VA_ARGS__) /* Valid tag, extract the hardcoded line number */
// clang-format on

/**
 * @brief Checks if a tag name is valid
 */
// clang-format off
#define AA_IS_TAG(x) AA_CAT(AA_IS_TAG_, AA_IS_IN_PARENS(x))(x)
#define AA_IS_TAG_0(x) 0                                  /* Input must be in parentheses to possibly be a tuple. */
#define AA_IS_TAG_1(x) AA_BOOL(AA_CAT(AA_TAG_, AA_1ST x)) /* Pattern match on the tag name. */

#define AA_TAG_AA_LINE  AA_PROBE()
#define AA_TAG_AA_LINES AA_PROBE()
// clang-format on

/**
 * Avoid hardcoded line numbers in nonmatching builds
 */
// clang-format off
#if defined(NONMATCHING)
#define AA_EVAL_TAG(lines_impl, real_line, tuple) real_line
#else
#define AA_EVAL_TAG(lines_impl, real_line, tuple) AA_CAT(AA_EVAL_TAG_, AA_1ST tuple)(lines_impl, tuple)
#define AA_EVAL_TAG_AA_LINE(lines_impl, tuple)    AA_2ND tuple
#define AA_EVAL_TAG_AA_LINES(lines_impl, tuple)   AA_FWD(lines_impl, AA_2ND tuple)
#endif
// clang-format on

#endif
