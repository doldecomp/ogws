# Contributing

Thank you for your interest in the project!

We ask that you please follow these contribution guidelines to ensure consistency across the codebase and its documentation.

## Project Structure

```text
└── src / include:
    ├── egg: Nintendo EAD middleware
    ├── MetroTRK: Metrowerks Target Resident Kernel (TRK) Debugger
    ├── MSL: Metrowerks Standard Library
    ├── nw4r: NintendoWare for Revolution (NW4R) SDK
    ├── Pack: Revolution Pack Project (RP)
    ├── revolution: Revolution (RVL) SDK
    ├── runtime: CodeWarrior compiler runtime
    └── RVLFaceLib: Revolution Face Library (RFL)
```

## File Formats

Please use the following file extensions for code:

| File Extension | Usage                                                |
| -------------- | ---------------------------------------------------- |
| `*.c`          | C function definition(s)                             |
| `*.cpp`        | C++ function/class definition(s)                     |
| `*.h`          | C/C++ function/class declaration(s)                  |
| `*.hpp`        | Large C++ template definitions that must be included |

## Style Guide

This repository contains a `.clang-format` configuration file which handles most of the code formatting automatically.

Even then, there are some style elements that require manual effort.

### Header Guards

Although this project will likely always use the CodeWarrior compiler, which supports the `#pragma once` directive, please use standard include guards instead.

This is done both for readability purposes and to provide context about the file inside the guard:

- `#ifndef EGG_CORE_ARCHIVE_H` -> `include/egg/core/eggArchive.h`
- `#ifndef NW4R_UT_LIST_H` -> `include/nw4r/ut/ut_list.h`

#### Guard syntax

Please use the following format:

```cpp
#ifndef {LIBRARY}_{MODULE}_{FILENAME}_H
#define {LIBRARY}_{MODULE}_{FILENAME}_H

// . . .

#endif
```

Identifier terms separated by case/underscores should be converted to underscores in the guard name:

- `myClass` -> `MY_CLASS`
- `MyClass` -> `MY_CLASS`
- `My_Class` -> `MY_CLASS`
- `MYClass` -> `MY_CLASS`

> [!IMPORTANT]
> The only exception is for Pack Project (RP) files. The classes exist in the global namespace, and as such often include the module name in *both the directory and filename*:
>
> - `include/Pack/RPGraphics/RPGrpRenderer.h` -> `#ifndef RP_GRAPHICS_RENDERER_H`
> - `include/Pack/RPUtility/RPUtlBaseFsm.h` -> `#ifndef RP_UTILITY_BASE_FSM_H`
> - `include/Pack/RPAudio/RPSndAudioMgr.h` -> `#ifndef RP_AUDIO_SND_AUDIO_MGR_H`

### Include Directives

*Include-what-you-use.* Unnecessary `#include` directives only increase the duration of compilation.

#### Include syntax

Please use the `<>` characters over `""` when writing include paths, and use filepaths relative to `include/` or `lib/`:

```cpp
#include "include/Pack/RPGraphics.h" // ❌ Don't do this!!!
#include <include/Pack/RPGraphics.h> // ❌ Don't do this!!!
#include "Pack/RPGraphics.h"         // ❌ Don't do this!!!
#include <Pack/RPGraphics.h>         // ✅ Do this!!!
```

#### Vs. forward declarations

If a forward declaration can resolve the dependency, favor that over `#include`'ing the corresponding file:

```cpp
#include <Pack/RPGraphics.h> // ❌ Don't do this!!!

class RPGrpRenderer {
public:
    void AppendDrawObject(IRPGrpDrawObject* pDrawObject);
```

```cpp
// Forward declarations
class IRPGrpDrawObject; // ✅ Do this!!!

class RPGrpRenderer {
public:
    void AppendDrawObject(IRPGrpDrawObject* pDrawObject);
```

The only exception is when dealing with symbols from other libraries:

```cpp
#include <egg/core.h>   // ✅ From different library, so #include is OK.

// Forward declarations
class IRPGrpDrawObject; // ✅ From same library, so forward declare it.
namespace EGG {
class Heap; // ❌ Don't do this!!! Heap is from the EGG library, not RP!
}

class RPGrpRenderer {
public:
    static void SetEfbClearColor(const EGG::Color& color);
    void AppendDrawObject(IRPGrpDrawObject* pDrawObject);
```

If you do need to write forward declarations, please write a comment as follows:

```cpp
// Forward declarations
class IRPGrpDrawObject;
class IRPGrpModelCallback;
class IRPGrpHostIOSocket;
```

Forward declarations should be sorted lexicographically (this includes the `class`/`struct` keywords).

#### Public header files

Many libraries/modules have a "public" or "external" header file which will, in-turn, `#include` all of its internal files.

For example, `include/revolution/NAND.h` is the public header file for the NAND library:

```cpp
#ifndef RVL_SDK_PUBLIC_NAND_H
#define RVL_SDK_PUBLIC_NAND_H
#ifdef __cplusplus
extern "C" {
#endif

#include <revolution/NAND/NANDCheck.h>
#include <revolution/NAND/NANDCore.h>
#include <revolution/NAND/NANDOpenClose.h>
#include <revolution/NAND/nand.h>

#ifdef __cplusplus
}
#endif
#endif
```

> [!CAUTION]
> Using public headers is OK as long as:
>
> - They are from another library
> - You are writing the `#include` directive in an implementation file (`*.c`/`*.cpp`)
>
Otherwise, it is very easy to form a circular dependency. Here's an example!

`egg/core/eggDvdFile.h`:

```cpp
#include <egg/core.h>         // ❌ It will cause a circular dependency!
#include <egg/core/eggFile.h> // ✅ Include only what you use.
#include <revolution/DVD.h>   // ✅ DVD is in another library (RVL SDK).
```

`egg/core/eggDvdFile.cpp`:

```cpp
#include <egg/core.h>         // ✅ OK because this is the implementation file!
#include <egg/core/eggFile.h> // ✅ Also OK.
#include <revolution/DVD.h>   // ✅ DVD is in another library (RVL SDK).
```

#### Types headers

All header files must at least include their corresponding types header file:

| Library    | Types header                 |
| ---------- | ---------------------------- |
| NW4R       | `<nw4r/types_nw4r.h>`        |
| EGG        | `<egg/types_egg.h>`          |
| RP         | `<Pack/types_pack.h>`        |
| All others | `<types.h>`                  |

### Naming Scheme

> [!IMPORTANT]
> The only exceptions to the rules below are identifiers that must be named otherwise for the sake of decompilation accuracy.
>
> This includes functions/data with known symbols, and any identifiers whose names are revealed by assertions and other strings in the binary.

#### Unknown naming

Identifiers often take placeholder names in decompilation. This may be due to a lack of understanding, or stubbed debugging features.

Unknown function names should use the format `fn_<address>`:

```cpp
void fn_801201DC();
```

Unknown data names should use the format `unk<offset>`:

```cpp
u32 unk4C; // at 0x4C
```

#### Function naming

When no relevant official names exist, please write function names in camelCase:

```cpp
void my_function(); // ❌ Don't do this!!!
void MyFunction();  // ❌ Don't do this!!!
void myFunction();  // ✅ Do this!!!
```

> [!IMPORTANT]
> Pack Project modules are known to declare PascalCase functions even in classes where camelCase is the convention.
>
> These exceptions are usually engine lifecycle functions (`Configure`, `LoadResource`, `Reset`, `Calculate`, `Exit`, `UserDraw`, `DebugDraw`).

#### Data naming

Please use the following prefixes for data members/function parameters:

| Prefix | Meaning                                                     |
| ------ | ----------------------------------------------------------- |
| `m`    | Protected/private variables of a `class`/`struct`           |
| `c`    | Variables with constant storage (`static` & non-`static`)   |
| `s`    | Variables with static lifetime                              |
| `p`    | Variables of a pointer type                                 |

The order of this table is the priority of the prefixes. Excluding the pointer prefix (`p`), they are mutually exclusive.

For multi-level pointers, express their depth by duplicating the prefix:

```cpp
s32*           pCount;
DFSurfHeader** ppSurface;
```

If no prefix is required, write the name in camelCase.

### Enum naming

When no relevant official names exist, enum types should be prefixed with an `e`. Their values should be written in PascalCase, and be prefixed with a `c` followed by the enum's type name:

```cpp
enum eActorType {
    cActorType_Scene,
    cActorType_Static,
```

### Macro naming

When no relevant official names exist, macros should be written in uppercase SNAKE_CASE. Their parameters should be written in camelCase.

### Declaration Order

Please use the following order when writing C++ classes:

1. Public members
2. Protected members
3. Private members

#### Order per section

For each visibility (public/protected/private), use the following order of declarations:

**Re-declare the access modifier at this point!**

1. Type aliases (`friend`, `typedef`, `using`)
1. Nested types
1. Literal constants

**Re-declare the access modifier at this point!**

1. Static "construct" or "create" function if the constructor is inaccessible
1. Constructor(s) and assignment operator(s)
1. Destructor
1. Implicit conversion operators
1. All other operators
1. Virtual functions
1. All other non-static functions
1. All static functions

**Re-declare the access modifier at this point!**

1. All non-static members
1. All constant, static members
1. All non-constant, static members

### Doxygen

This repository uses [Doxygen](https://www.doxygen.nl) as the standard format for documentation.

#### Doxygen syntax

- Use the `@` prefix to issue Doxygen commands, rather than `\`.
- Use `//!` for single-line Doxygen comments, rather than  `///`.

#### Doxygen groups

The only required Doxygen grouping is for modules that are not distinguished by namespaces. This is especially true for C code where there is no such construct as a "namespace".

For example, the Doxygen group hierarchy `NW4R` -> `ut` is represented by the contents of the namespace `nw4r::ut`.

For some libraries, this relation does not occur. EGG has many modules but only one namespace. To get around this, the contents of their header files are divided into Doxygen groups depending on the directory the file is in.

Below is the outline of `egg/core/eggDvdFile.h`. It exists in the `core` module of EGG, but must be explicitly placed into a Doxygen group because it only uses the root `EGG` namespace:

```cpp
#ifndef EGG_CORE_DVD_FILE_H
#define EGG_CORE_DVD_FILE_H
#include <egg/types_egg.h>

namespace EGG {
//! @addtogroup egg_core
//! @{

    // File contents . . .

//! @}
} // namespace EGG

#endif
```

> [!NOTE]
> Due to this repository being in its early stages, it is not important to include documentation in files outside of the Pack Project modules (the "game code").

**To see a list of all Doxygen groups, please see `include/decomp/__doxygen.hpp`.**

#### Comments

Comments do not have heavy restrictions, but they should follow a consistent format to generate readable Doxygen pages:

##### Function comments

When documenting functions, write the `@brief` description such that it could be prefixed with "This function" and still make sense:

```cpp
// ❌ [This function] **CLEAR** the memory buffer
/**
 * @brief Clear the memory buffer
 */
void Clear();

// ✅ [This function] **CLEARS** the memory buffer
/**
 * @brief Clears the memory buffer
 */
void Clear();
```

To refer to the object or class being described, use "this" instead of "the":

```cpp
class Puzzle {
    // ❌ Refer to the object with "this", not "the"
    /**
    * @brief Resets the puzzle state
    */
    void Reset();

    // ✅ Nice!
    /**
    * @brief Resets this puzzle's state
    */
    void Reset();
```

If the function is a simple check that returns a boolean result, start the description with "Tests whether":

```cpp
/**
 * @brief Tests whether the buffer is empty
 */
bool Empty() const;
```

Functions should document all parameters with the `@param` command:

```cpp
/**
 * @brief Advances this stream's position
 *
 * @param dir Seek direction
 * @param offset Seek offset
 */
void Seek(eSeekDir dir, s32 offset);
```

If the return value is not obvious, explain its purpose with the `@return` command:

> [!WARNING]
> It is easy to accidentally use `@returns` (with the "s") instead of `@return`.
>
> Please use `@return` in your documentation.

```cpp
/**
 * @brief Writes data to this stream (internal implementation)
 *
 * @param pSrc Source buffer
 * @param size Number of bytes to write
 * @return Number of bytes written, or DVD error code
 */
s32 WriteImpl(const void* pSrc, u32 size);
```

If a pointer/reference typed parameter is meant to be initialized through a function, mark it as an `out` parameter:

```cpp
/**
 * @brief Gets the console's IP address
 *
 * @param[out] addr IPv4 address
 */
void GetHostAddr(SockAddr4& addr)
```

Doxygen also provides the `[in]` tag to mark input parameters.

To avoid redundancy, please only use this tag if the parameter is *both an in and out parameter*. This is common with "in-place" algorithms:

```cpp
/**
 * @brief Performs the Fisher-Yates shuffle algorithm to generate a random
 * permutation of the specified values
 *
 * @param[in,out] rArray Input array (shuffled in-place)
 * @param size Length of input array
 */
void Shuffle(int* pArray, size_t size) {
```

##### Structure comments

Structures (`struct`/`class`) should at least provide a `@brief` description:

```cpp
/**
 * @brief Interface for binary file serialization/deserialization
 */
class IBinary {
public:
```

##### Enum comments

Enumerations (`enum`) should at least provide a `@brief` description.

To document individual values, write a single-line Doxygen comment either above (`//!`) or next to (`//!<`) the values:

```cpp
/**
 * @brief Stream seek origin
 */
enum eSeekDir {
    cSeekDir_Begin,   //!< Relative to the start position
    cSeekDir_Current, //!< Relative to the current position
    cSeekDir_End      //!< Relative to the end position
};
```

```cpp
/**
 * @brief Stream seek origin
 */
enum eSeekDir {
    //! Relative to the start position
    cSeekDir_Begin,
    //! Relative to the current position
    cSeekDir_Current,
    //! Relative to the end position
    cSeekDir_End
};
```

##### Macro comments

Macros can be documented like functions, but also a single-line comment will suffice when there are no parameters, or their purpose is obvious:

```cpp
/**
 * @brief Helper for creating version numbers
 * 
 * @param major Major version number
 * @param minor Minor version number
 */
#define VERSION(major, minor) ((major << 8) | minor)

//! Helper for creating version numbers
#define VERSION(major, minor) ((major << 8) | minor)
```

##### Data comments

Data members should provide a brief description on a single-line.

```cpp
//! Whether this stream is open
bool mIsOpen; 
//! Current position in the data source
u32 mPosition;
```

##### Constructor/Destructor comments

The brief description for constructors should be "Constructor", and the brief description for destructors should be "Destructor":

```cpp
/**
 * @brief Constructor
 */
IStream();

/**
 * @brief Destructor
 */
virtual ~IStream();
```

If there are many constructor overloads for purposes such as moving/copying, feel free to specify the constructor "type" in the Doxygen detailed description:

```cpp
/**
 * @brief Constructor
 */
Optional();

/**
 * @brief Constructor
 * @details Null constructor
 */
Optional(NullOpt);

/**
 * @brief Constructor
 * @details Copy constructor
 *
 * @param other Optional value
 */
Optional(const Optional& other);

/**
 * @brief Constructor
 * @details Copy constructor
 *
 * @param value Value
 */
Optional(const T& value);
```

#### Statement comments

When writing statement-level comments, please try to make sure you are actually solving one of the following problems:

- The purpose (the "*why*") of the code statement is unclear:

```cpp
void IScene::Configure() {
    // . . . . .

    // 2D view is required for drawing layouts (✅ Explains purpose!)
    RPGrpRenderer::GetCurrent()->CreateView2D(1, pScreen);
    RPGrpRenderer::GetCurrent()->CorrectView();

    // Derived class behavior (✅ Explains purpose!)
    OnConfigure();
}
```

- The functionality (the "*what*") of the code statement is unclear:

```cpp
int Decomp::decodeSZS(u8* pSrc, u8* pDst) {
    // . . . . .

    // Literal (chunk bit is set) (✅ Provides context!)
    if (chunk & bit) {
        pDst[dstIdx++] = pSrc[srcIdx++];
    }
    // Back-reference (chunk bit is not set) (✅ Provides context!)
    else {
        // Next bytes contain run offset, length (✅ Provides context!)
        int packed = pSrc[srcIdx] << 8 | pSrc[srcIdx + 1];
        srcIdx += 2;
```

While the latter may traditionally be seen as a sign to refactor, we often do not have this freedom with decompilation. In these cases, statement-level comments explaining *what* is happening is appreciated.

For simple code statements, or statements where the functionality is obvious, please do not restate the logic in comment form:

```cpp
void DvdFile::initiate() {
    // Initializes the mutexes (❌ This is a redundant explanation!!!)
    OSInitMutex(&mSyncMutex);
    OSInitMutex(&mAsyncMutex);

    // Initializes the message queues (❌ This is a redundant explanation!!!)
    OSInitMessageQueue(&mSyncQueue, mSyncBuffer, ARRAY_SIZE(mSyncBuffer));
    OSInitMessageQueue(&mAsyncQueue, mAsyncBuffer, ARRAY_SIZE(mAsyncBuffer));
}
```

#### TO-DO comments

In situations where you want to make a note of something for later, a "TODO" comment can be very useful.

> [!TIP]
> We often use these types of comments to:
>
> - Highlight a "fakematch", or equivalent code that is likely not accurate or written in a non-portable manner
> - Make a note of an unknown concept
> - Make a note of changes to make during a future refactor

Please include your online alias or Git username in TODO comments, so people seeking further clarification will know who to contact:

```cpp
// ✅ Provides context, and includes an author name!
// TODO(kiwi) Permuter fake(?)match
font_u8 = (u8*)font;
*widthOut = (font_u8 + font->widthTableOfs)[code];

// ❌ Provides no context or author name!
// TODO
void __OSGetDiscState(u8* out) {
    u32 flags;
```

#### Bug comments

To highlight a bug or oversight in the code, use the `@bug` Doxygen command:

```cpp
template <u32 N> struct ResNameDataT {
    u32 len; // at 0x0
    // @bug 'N' already includes the null terminator
    char str[ROUND_UP(N + 1, 4)]; // at 0x4
};
```

```cpp
// @bug Typo of 'i'
if (rSetting.mColorInput.mTevColor[1] ==
    ColorInput::TEVCOLOR1_2) {
```

```cpp
if (chan < WPAD_CHAN0 || chan >= WPAD_MAX_CONTROLLERS) {
    // @bug Will be interpreted as TRUE
    return RFLErrcode_WrongParam;
}
```

When fixing bugs, wrap the code in an `#if defined(BUG_FIX)`:

```cpp
if (chan < WPAD_CHAN0 || chan >= WPAD_MAX_CONTROLLERS) {
    // @bug Will be interpreted as TRUE
#if defined(BUG_FIX)
    return FALSE;
#else
    return RFLErrcode_WrongParam;
#endif
}
```
