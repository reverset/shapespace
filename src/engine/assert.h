#ifndef SHAPESPACE_ASSERT_H
#define SHAPESPACE_ASSERT_H

#include "logging.h"

#ifndef NDEBUG
#define ASSERT(x, msg)           \
    do {                        \
        if (!(x)) {             \
            Logging::fatal(msg); \
        }                       \
    } while (false)
#else
#define ASSERT(x, msg) ((void)0)
#endif

#ifndef NDEBUG

#define ASSERT_OR_LOG(x, msg) ASSERT(x, msg)

#else

#define ASSERT_OR_LOG(x, msg)           \
    do {                                \
        if (!(x)) {                     \
            Logging::logError(msg);     \
            Logging::logStacktrace();   \
        }                               \
    } while (false)                     \

#endif

#endif //SHAPESPACE_ASSERT_H
