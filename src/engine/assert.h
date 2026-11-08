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

#endif //SHAPESPACE_ASSERT_H
