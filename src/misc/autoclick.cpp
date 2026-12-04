#include <atomic>
#include <cstdint>
#include <emmintrin.h>
#include <thread>

#include "autoclick.hpp"
#include "polyhook2/Detour/x64Detour.hpp"
#include "../util.hpp"

#include "../offset.hpp"
#include "../state.hpp"
#include "../mem.hpp"
#include "../main.hpp"

using LoadingEnd = void(*)();
LoadingEnd LoadEnd = nullptr;
std::uint64_t LoadEndCB = 0ull;

using clickablebtn = void*(__fastcall*)(int a1, unsigned __int16 a2, const void *a3, int a4);
clickablebtn cbtn = nullptr;

std::uint64_t MapIdAddress = 0ull;
std::uint32_t MapIdOffset = 0u;
std::uint32_t g_MapId = 0u; // read from memory

std::unique_ptr<PLH::x64Detour> pLoadEnd = nullptr;

std::atomic<bool> EndLoad = { false };

namespace autoclick {

    void LoadingEndDetour() {
        EndLoad.store(true, std::memory_order_seq_cst);
    	return PLH::FnCast(LoadEndCB, LoadEnd)();
    }
    
    void ClickThread() {
        while(ThreadLoop) {
            util::HighResSleep(1);
            std::int32_t btn = 0;
        	
            while (!EndLoad.load(std::memory_order_seq_cst)) {
                if (!ThreadLoop) {
                    break;
                }
                util::HighResSleep(1);
            }
            
            const std::uintptr_t pMapID = mem::FindAddress(MapIdAddress, { MapIdOffset });
        	if (pMapID != 0ull) {
        		g_MapId = *std::bit_cast<std::uint32_t*>(pMapID);
        	}
            
           	if (ST::EFMStone) {
          		switch (g_MapId) {
         			case 19372: btn = 0x6AB; break; // professor
         			case 19389: btn = 0x743; break; // archbishop
         			case 19385: btn = 0x4CA; break; // manticore
         			case 19393: btn = 0x3BE; break; // diadalos
         			case 19376: btn = 0x59C; break; // granom
         			case 19364: btn = 0xA4C; break; // chiron
         			case 19380: btn = 0x38C; break; // serpentra
         			case 19360: btn = 0x7E4; break; // mist
         			case 19355: btn = 0x38B; break; // guardian
         			case 19351: btn = 0x352; break; // volcano
         			case 19368: btn = 0xDB6; break; // typhoon
                
                    // nest stone
         			// case 19013: btn = 0x58B; break; // granom nest
         			// case 19022: btn = 0x314; break; // diadalos nest
         			// case 19001: btn = 0x315; break; // volcano nest
         			// case 19003: btn = 0x33E; break; // guardian nest
         			// case 19005: btn = 0x6B7; break; // mist nest
         			// case 19012: btn = 0x5A9; break; // professor k nest
         			// case 19020: btn = 0x729; break; // archbishop nest
         			// case 19680: btn = 0x28C; break; // gigantes nest
         			// case 19019: btn = 0x48F; break; // manticore nest
         			// case 19016: btn = 0x32F; break; // serpentra nest
         			// case 19007: btn = 0xA33; break; // chiron nest
         			// case 19011: btn = 0xD5A; break; // typhoon kim nest
                    default:
                        EndLoad.store(false, std::memory_order_seq_cst);
                        continue;
          		}
           	}
            util::HighResSleep(1000);
            
            if (btn && cbtn != nullptr) {
                cbtn(btn, 3, 0, 0);
            }
            EndLoad.store(false, std::memory_order_seq_cst);
        }
    }
    
    void Hook() {
       	if (ADRS::Data[PtrType::ClickableCall] != nullptr) {
    		cbtn = std::bit_cast<clickablebtn>(ADRS::Data[PtrType::ClickableCall]);
    	}
       	if (ADRS::Data[PtrType::MapIdAddress] != nullptr) {
            MapIdAddress = mem::moduleBase + mem::FindRVA(mem::moduleBase, ADRS::Data[PtrType::MapIdAddress], 3);
    	}
    	if (ADRS::Data[PtrType::MapIdOffset] != nullptr) {
    		MapIdOffset = *std::bit_cast<uint32_t*>(std::bit_cast<uintptr_t>(ADRS::Data[PtrType::MapIdOffset]) + 3);
    	}
        std::thread(ClickThread).detach();
       	if (ADRS::Data[PtrType::LoadingEnd] != nullptr) {
    		pLoadEnd = std::make_unique<PLH::x64Detour>(std::bit_cast<uint64_t>(ADRS::Data[PtrType::LoadingEnd]), std::bit_cast<uint64_t>(&LoadingEndDetour), &LoadEndCB);
    		pLoadEnd->hook();
    	}
    }
    
}