#ifndef _GLOBAL_GLOBAL_H_
#define _GLOBAL_GLOBAL_H_

/**
 * /file
 *
 * Added prefix `g` to files in this projects, including current file `global.h`.
 *
 * There are several files in `V3DLib` with the same name, leading to compiler/linker confusion.
 *
 * The most confusing one was 'string.h', it conflicted with the `string.h` in the system libraries.
 * Weird errors ensued, in the sense of:
 *
 *     /usr/include/c++/12/cstring:77:11: error: ‘memchr’ has not been declared in ‘::’
 *        77 |   using ::memchr;
 */

#include "ghelpers.h"
#include "debug.h"
#include "basics.h"
#include "Timer.h"
#include "gstring.h"
#include "Log.h"
#include "Exception.h"

#endif // _GLOBAL_GLOBAL_H_
