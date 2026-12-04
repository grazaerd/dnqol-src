#ifndef MEM_HPP
#define MEM_HPP

#include <bit>
#include <cstdint>
#include <charconv>
#include <cstring>
#include <format>
#include <processthreadsapi.h>
#include <Psapi.h>
#include <string>
#include <string_view>
#include <TlHelp32.h>
#include <unordered_map>

#include <windef.h>
#include <winbase.h>
#include <winuser.h>

#include "Pattern16.h"
#include "imgui.h"
#include "guistring.hpp"

namespace mem {
	#define PUSH_ALL_REGISTERS()            \
    asm volatile (                          \
        "pushq %rax\n"                      \
        "pushq %rcx\n"                      \
        "pushq %rdx\n"                      \
        "pushq %rbx\n"                      \
        "pushq %rbp\n"                      \
        "pushq %rsi\n"                      \
        "pushq %rdi\n"                      \
        "pushq %r8\n"                       \
        "pushq %r9\n"                       \
        "pushq %r10\n"                      \
        "pushq %r11\n"                      \
        "pushq %r12\n"                      \
        "pushq %r13\n"                      \
        "pushq %r14\n"                      \
        "pushq %r15\n"                      \
    );

	#define POP_ALL_REGISTERS()             \
	asm volatile (                          \
		"popq %r15\n"                       \
		"popq %r14\n"                       \
		"popq %r13\n"                       \
		"popq %r12\n"                       \
		"popq %r11\n"                       \
		"popq %r10\n"                       \
		"popq %r9\n"                        \
		"popq %r8\n"                        \
		"popq %rdi\n"                       \
		"popq %rsi\n"                       \
		"popq %rbp\n"                       \
		"popq %rbx\n"                       \
		"popq %rdx\n"                       \
		"popq %rcx\n"                       \
		"popq %rax\n"                       \
	);
    inline const std::uintptr_t moduleBase = std::bit_cast<std::uintptr_t>(GetModuleHandleA(nullptr));
	inline MEMORY_BASIC_INFORMATION mbi{};
	inline MEMORY_BASIC_INFORMATION mbi_r{};
	inline uint64_t modulesz = 0ull;
	
	inline bool KeyState(const int& key) {
		return ((GetAsyncKeyState(key) & 0x8000));
	}
	// inline bool KeyState2(const int& key) {
 //        static std::unordered_map<int, bool> previousState;

 //        bool currentState = (GetAsyncKeyState(key) & 0x8000) != 0;
 //        bool pressed = currentState && !previousState[key];

 //        previousState[key] = currentState;
 //        return pressed;
 //    }
	inline int InputFloatCallback(ImGuiInputTextCallbackData* data) {
		return !((data->EventChar == '-') || ((data->EventChar >= '0') && (data->EventChar <= '9')));
	}

	inline bool is_bad_ptr(const std::uintptr_t* ptr) {
		static constexpr auto MIN_APP_ADDRESS = 0x7FFE3000; //default is 0x00010000 //100000000
		static constexpr auto MAX_APP_ADDRESS = 0x7FFFFFFEFFFF; //7FFE3000
		return ((*ptr < MIN_APP_ADDRESS) || (*ptr > MAX_APP_ADDRESS));
	}
	inline bool can_read_ptr(std::uintptr_t* ptr) {
		VirtualQuery(ptr, &mbi, sizeof(mbi));

		return (!(mbi.Protect & PAGE_GUARD) && mbi.Protect != PAGE_NOACCESS && mbi.State == MEM_COMMIT &&
			mbi.Protect & (PAGE_READONLY | PAGE_EXECUTE_READ | PAGE_READWRITE | PAGE_EXECUTE_READWRITE));
	}
	inline std::uint32_t FindRVA(const std::uintptr_t& modbase, const void* Address, const std::uint8_t MinLength) {
		// https://godbolt.org/z/hKrxf8aEE
		// DWORD (unsigned long) in MSVC is 4294967295 but in gcc is 18446744073709551615
		// std::uint32_t is 4294967295 at both compiler

		static constexpr std::uint8_t MaxLength = 7;
		const std::uint32_t RVA = *std::bit_cast<std::uint32_t*>(std::bit_cast<uintptr_t>(Address) + MinLength);
		return static_cast<std::uint32_t>((RVA + static_cast<std::uint32_t>(std::bit_cast<uintptr_t>(Address) + MaxLength)) - modbase);
	}
	inline bool RWPtr(std::uintptr_t* ptr) {
		VirtualQuery(ptr, &mbi_r, sizeof(mbi_r));

		return (mbi_r.Protect & PAGE_READWRITE);
	}
	inline std::uintptr_t FindAddress(const std::uintptr_t& ptr, const std::initializer_list<unsigned int>& offsets) {
		auto address = ptr;
		//#pragma unroll 4
		for (const auto& offset : offsets) {
			if (/* is_bad_ptr(std::bit_cast<std::uintptr_t*>(address)) && */!can_read_ptr(std::bit_cast<std::uintptr_t*>(address))) {
				return 0ULL;
			}
			address = *std::bit_cast<std::uintptr_t*>(address) + offset;
		}
		return address;
	}
	inline size_t GetModuleSize(HMODULE module) {
        if (!module) {
            return 0;
        }
    
        const auto base = std::bit_cast<const BYTE*>(module);
        const auto dos  = std::bit_cast<const IMAGE_DOS_HEADER*>(base);
        const auto nt   = std::bit_cast<const IMAGE_NT_HEADERS*>(base + dos->e_lfanew);
    
        return nt->OptionalHeader.SizeOfImage;
    }
	//inline DWORD_PTR GetProcessBaseAddress(DWORD processID) {
	//	// NOLINTBEGIN
	//	DWORD_PTR   baseAddress = -1;
	//	HANDLE      processHandle = OpenProcess(PROCESS_ALL_ACCESS, FALSE, processID);
	//	HMODULE* moduleArray = 0;
	//	LPBYTE      moduleArrayBytes = 0;
	//	DWORD       bytesRequired = 0;
	//	// NOLINTEND
	//	if (processHandle) {
	//		if (EnumProcessModules(processHandle, NULL, 0, &bytesRequired)) {
	//			if (bytesRequired) {
	//				moduleArrayBytes = (LPBYTE)LocalAlloc(LPTR, bytesRequired);

	//				if (moduleArrayBytes) {
	//					moduleArray = (HMODULE*)moduleArrayBytes;

	//					if (K32EnumProcessModules(processHandle, moduleArray, bytesRequired, &bytesRequired)) {
	//						baseAddress = (DWORD_PTR)moduleArray[0];
	//					}

	//					LocalFree(moduleArrayBytes);
	//				}
	//			}
	//		}

	//		CloseHandle(processHandle);
	//	}

	//	return baseAddress;
	//}

	// inline DWORD GetProcId(const LPCSTR procName)
	// {
	// 	PROCESSENTRY32 procEntry;
	// 	procEntry.dwSize = sizeof(procEntry);
	// 	HANDLE hSnap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
	// 	if (hSnap == INVALID_HANDLE_VALUE) {
	// 		return 0;
	// 	}
	// 	if (Process32First(hSnap, &procEntry)) {
	// 		while (Process32Next(hSnap, &procEntry)) {
	// 			if (std::strcmp(procEntry.szExeFile, procName) == 0) {
	// 				CloseHandle(hSnap);
	// 				return procEntry.th32ProcessID;
	// 			}
	// 		}
	// 	}

	// 	CloseHandle(hSnap);
	// 	return 0;
	// }
	// inline HANDLE GetProcessByName(LPCSTR name)
	// {
	// 	DWORD pid = 0;
	// 	HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
	// 	PROCESSENTRY32 process;
	// 	ZeroMemory(&process, sizeof(process));
	// 	process.dwSize = sizeof(process);
	// 	if (Process32First(snapshot, &process))
	// 	{
	// 		do

	// 		{
	// 			if (_stricmp(process.szExeFile, name) == 0)
	// 			{
	// 				pid = process.th32ProcessID;
	// 				break;
	// 			}
	// 		} while (Process32Next(snapshot, &process));
	// 	}

	// 	CloseHandle(snapshot);

	// 	if (pid != 0)
	// 	{
	// 		return OpenProcess(PROCESS_ALL_ACCESS, FALSE, pid);
	// 	}

	// 	return NULL;
	// }

	//if VP is detected use NtProtectVirtualMemory
	//https://www.unknowncheats.me/forum/3577417-post2.html
	inline void Patch(void* dst, const void* src, std::uint32_t size) {
		if (dst == nullptr) {
			return;
		}
		unsigned long oldProtect = 0U;
		VirtualProtect(dst, size, PAGE_EXECUTE_READWRITE, &oldProtect);
		std::memcpy(dst, src, size);
		VirtualProtect(dst, size, oldProtect, &oldProtect);
	}
	inline void PatternScan(const std::string& sig, void*& address) {
		void* regionStart = std::bit_cast<void*>(moduleBase);
		const std::size_t regionSize = modulesz;
		address = Pattern16::scan(regionStart, regionSize, sig);
	}
	inline std::uint64_t GetCallAddress(const std::int64_t Address) {
		static constexpr std::uint8_t revjmp = 1;
		static constexpr std::uint8_t skipbytes = 5;
		return static_cast<std::uint64_t>(Address +
									*std::bit_cast<std::int32_t*>(Address + revjmp) +
									skipbytes);
	}
	//inline DWORD GetProcessIdFromWindow(HWND hwnd) {
	//	// NOLINTBEGIN
	//	DWORD processId = -1;
	//	// NOLINTEND
	//	GetWindowThreadProcessId(hwnd, &processId);
	//	return processId;
	//}
	// inline void AddIterateAddress(void* address, const std::uint16_t range, const char* found) {

	// }
	// inline void SubIterateAddress(void* address, const std::uint16_t range, const char* found) {

	// }
	//std::equal_to
	inline const char* btos(const bool membool) {
		if (membool) {
			return GuiStr::TrueStr;
		}
		return GuiStr::FalseStr;
	}
	inline bool stob(std::string_view str) {
		if (str == static_cast<const char*>(GuiStr::TrueStr) || str == static_cast<const char*>("true")) {
			return true;
		} else if (str == static_cast<const char*>(GuiStr::FalseStr) || str == static_cast<const char*>("false")) {
			return false;
		}
		return false;
	}
	inline std::string ftos(const float memfloat) {
		return std::format("{:.3f}", memfloat);
	}
	inline std::string itos(const int memint) {
		return std::format("{}", memint);
	}
	inline int stoimem(std::string_view str){
		int value = 120;
		std::from_chars(str.data(), str.data() + str.size(), value);
		return value;
	}
	inline float stofmem(std::string_view str){
		float value = 0.0F;
		std::from_chars(str.data(), str.data() + str.size(), value);
		return value;
	}
}

#endif
