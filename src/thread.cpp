#include <minwindef.h>
#include <handleapi.h>
#include <processthreadsapi.h>
#include <tlhelp32.h>
#include <thread>

namespace Threading {
    
    #define THREAD_PRIO_TIME_CRITICAL 15
    
    static const DWORD GameID = GetCurrentProcessId();
    
    static THREADENTRY32 te32 = { sizeof(THREADENTRY32) };
    
    void SetThrdRtlPrio() {
            const HANDLE hThreadSnap = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0);
            while (Thread32Next(hThreadSnap, &te32)) {
                std::this_thread::sleep_for(std::chrono::milliseconds(1));
                if (te32.th32OwnerProcessID == GameID && te32.tpBasePri != THREAD_PRIO_TIME_CRITICAL) {
                    SetThreadPriority(OpenThread(THREAD_SET_INFORMATION, 0, te32.th32ThreadID), THREAD_PRIO_TIME_CRITICAL);
                }
            }
            CloseHandle(hThreadSnap);
    }

}