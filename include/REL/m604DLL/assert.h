/* assert.h -- the MSL assert. The expression text, the file name and the line are part of .data and .text, so
 * every assert() stays on its retail line. */
#ifndef M604DLL_ASSERT_H
#define M604DLL_ASSERT_H

extern "C" void __msl_assertion_failed(const char *condition, const char *file, int line);

#define assert(condition) ((condition) ? ((void)0) : __msl_assertion_failed(#condition, __FILE__, __LINE__))

#endif
