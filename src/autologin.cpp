#include <cstdint>
#include "polyhook2/Detour/x64Detour.hpp"
#include <memory>
#include <polyhook2/ErrorLog.hpp>
#include "offset.hpp"
#include "autologin.hpp"

namespace login {

uint64_t cbID = 0ull;
uint64_t cbPass = 0ull;
uint64_t cbOK = 0ull;
uint64_t cbLogin = 0ull;
uint64_t cbNumpad = 0ull;

std::unique_ptr<PLH::x64Detour> pID;
std::unique_ptr<PLH::x64Detour> pPass;
std::unique_ptr<PLH::x64Detour> pOK;
std::unique_ptr<PLH::x64Detour> pNumpad;

__attribute((naked))
void AsmID() {
    asm volatile("mov %%rax, %[id] \n\t"
        "mov %[jmpid], %%rcx \n\t"
        "jmp *%%rcx \n\t"
    :: 
    [id] "m" (mID),
    [jmpid] "m" (cbID)
    : "memory"
    );
}

__attribute((naked))
void AsmPass() {
    asm volatile("mov %%rax, %[pass] \n\t"
        "mov %[jmppass], %%rcx\n\t"
        "jmp *%%rcx \n\t"
    :: 
    [pass] "m" (mPass),
    [jmppass] "m" (cbPass)
    : "memory"
    );
}
// for OK rax
// b2 ?? 48 8b c8 4c 8b 00 48 8b 5c 24
// reference for 5 args
// ff 90 ?? ?? ?? ?? 83 bb ?? ?? ?? ?? ?? 75 ?? ff 83
// input 5 args
// 40 53 55 56 57 41 56 48 81 ec ?? ?? ?? ?? 48 8b 05 ?? ?? ?? ?? 48 33 c4 48 89 84 24 ?? ?? ?? ?? 45 0f b6 f0 48 8d b9
__attribute((naked))
void AsmOK() {
    asm("mov %%rax, %[OK] \n\t"
        "mov %[jmpok], %%rcx\n\t"
        "jmp *%%rcx \n\t"
    :: 
    [OK] "m" (mOK),
    [jmpok] "m" (cbOK)
    : "memory"
    );
}

__attribute((naked))
void AsmtoLogin() {
    asm volatile("mov %[jmplog], %%r15\n\t"
        "movb $0x1, %[login] \n\t"
        "jmp *%%r15 \n\t"
    :: 
    [login] "m" (Login),
    [jmplog] "m" (cbLogin)
    : "memory"
    );
}
// https://godbolt.org/z/bhxvqxzqc
__attribute((naked))
void AsmNumpadPass() {
    asm volatile(
        "lea %[array], %%rdx \n\t"
        "mov %%rax, (%%rdx, %%r14) \n\t" // memory allocated by game
        "cmp $0x9, %%r14 \n\t"
        "jne fullInit \n\t"
        "movb $0x1, %[numpassOK] \n\t"
        "fullInit: \n\t"
        "mov %[jmplog], %%rdx\n\t"
        "jmp *%%rdx \n\t" 
    :: 
    [jmplog] "m" (cbNumpad),
    [array] "m" (mNumPad),
    [numpassOK] "m" (mSecondPass)
    : "memory"
    );
}

// auto login once, if they go back, use ctrl+1-5?
// give user option to auto login or choose account with auto proceed
// limit 80 on imguitext ID and 20 on pass
void hook() {
    if (ADRS::Data[PtrType::AutoLoginIdPass] != nullptr) {
        const std::uint64_t var = std::bit_cast<std::uint64_t>(ADRS::Data[PtrType::AutoLoginIdPass]);
        const uint64_t id = (var + 0x18);
        const uint64_t pass = (var + 0x31);
        pID = std::make_unique<PLH::x64Detour>(std::bit_cast<uint64_t>(id), std::bit_cast<uint64_t>(&AsmID), &cbID);
  		pID->hook();
        pPass = std::make_unique<PLH::x64Detour>(std::bit_cast<uint64_t>(pass), std::bit_cast<uint64_t>(&AsmPass), &cbPass);
        pPass->hook();
    }
    if (ADRS::Data[PtrType::LoginOK] != nullptr) {
        pOK = std::make_unique<PLH::x64Detour>(std::bit_cast<uint64_t>(ADRS::Data[PtrType::LoginOK]), std::bit_cast<uint64_t>(&AsmOK), &cbOK);
  		pOK->hook();
    }
    if (ADRS::Data[PtrType::GoConnect] != nullptr) {
        pLogin = std::make_unique<PLH::x64Detour>(std::bit_cast<uint64_t>(ADRS::Data[PtrType::GoConnect]), std::bit_cast<uint64_t>(&AsmtoLogin), &cbLogin);
  		pLogin->hook();
    }
}
    
}
