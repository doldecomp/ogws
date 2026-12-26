#include <Pack/RPAssert.h>
#include <Pack/RPKernel.h>

/**
 * @brief Work buffer for string formatting
 */
wchar_t* RPSysWideTextWriter::spStrExpBuffer = NULL;

/**
 * @brief Creates the text buffer
 */
void RPSysWideTextWriter::Initialize() {
    spStrExpBuffer = new wchar_t[cStrExpBufferSize];
    RP_ASSERT(spStrExpBuffer != NULL);
}
