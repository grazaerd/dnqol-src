#include "fpslimit.hpp"
#include "state.hpp"

#include <algorithm>
#include <bit>
#include <timeapi.h>
#include <profileapi.h>

#define INFINITE 0xffffffff

HANDLE HighResTimer;
int SchedulerPeriodMs;

namespace fpslimit {

void InitHighResSleep() {
    HighResTimer = CreateWaitableTimerExW(
        nullptr,
        nullptr,
        CREATE_WAITABLE_TIMER_HIGH_RESOLUTION,
        TIMER_ALL_ACCESS
    );

    TIMECAPS caps;
    timeGetDevCaps(&caps, sizeof caps);
    timeBeginPeriod(caps.wPeriodMin);
    SchedulerPeriodMs = std::bit_cast<int>(caps.wPeriodMin);

    LARGE_INTEGER qpf;
    QueryPerformanceFrequency(&qpf);
    QpcPerSecond = qpf.QuadPart;
}

void PreciseSleep(double seconds) {
    LARGE_INTEGER qpc;
    QueryPerformanceCounter(&qpc);
    const int64_t targetQpc = qpc.QuadPart + std::bit_cast<int64_t>(seconds * std::bit_cast<double>(QpcPerSecond));

    static constexpr double TOL = 0.00102;
    const int64_t maxTicks = SchedulerPeriodMs * 9500;
    while (true) {
        const double rem = std::bit_cast<double>(targetQpc - qpc.QuadPart) / std::bit_cast<double>(QpcPerSecond);
        const int64_t ticks = std::bit_cast<int64_t>((rem - TOL) * 1e7);
        if (ticks <= 0) break;

        LARGE_INTEGER due;
        due.QuadPart = -(ticks > maxTicks ? maxTicks : ticks);
        SetWaitableTimerEx(HighResTimer, &due, 0, nullptr, nullptr, nullptr, 0);
        WaitForSingleObject(HighResTimer, INFINITE);
        QueryPerformanceCounter(&qpc);
    }
    while (qpc.QuadPart < targetQpc) {
        YieldProcessor();
        QueryPerformanceCounter(&qpc);
    }
}

void FrameLimit() {
    const double TargetSec = 1.0 / std::clamp(ST::TargetFPS, ST::FPSLimitmin, ST::FPSLimitmax);
	static bool FirstFrame = true;
	LARGE_INTEGER now;
	QueryPerformanceCounter(&now);

	if (FirstFrame) {
		LastFrameQpc = now;
		FirstFrame = false;
	} else {
		const double elapsed = std::bit_cast<double>(now.QuadPart - LastFrameQpc.QuadPart) / std::bit_cast<double>(QpcPerSecond);
		if (elapsed < TargetSec) {
			PreciseSleep(TargetSec - elapsed);
			QueryPerformanceCounter(&now);
		}
		LastFrameQpc = now;
	}
}

}
