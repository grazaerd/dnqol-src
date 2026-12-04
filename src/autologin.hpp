#ifndef AUTOLOGIN_HPP
#define AUTOLOGIN_HPP

#include <cstdint>
#include <memory>
#include "polyhook2/Detour/x64Detour.hpp"

namespace login {
    
    // do not let compiler to optimize this
    
    inline bool volatile Login = false;
    
    inline bool volatile mSecondPass = false;
    
    inline uint64_t volatile mID = 0ull;
    
    inline uint64_t volatile mPass = 0ull;
    
    inline uint64_t volatile mOK = 0ull;
    
    inline std::array<uint64_t, 9> volatile mNumPad = {};
    
    inline std::unique_ptr<PLH::x64Detour> pLogin;
    
    void hook();

}

#endif