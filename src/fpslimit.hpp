#ifndef FPSLIMIT_HPP
#define FPSLIMIT_HPP

#include <cstdint>
#include <synchapi.h>

namespace fpslimit {

    inline int64_t QpcPerSecond;

    inline LARGE_INTEGER LastFrameQpc;

    void InitHighResSleep();

    void PreciseSleep(double seconds);

    void FrameLimit();
}

#endif
