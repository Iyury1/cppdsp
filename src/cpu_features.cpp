#include "cpu_features.hpp"

// MSVC intrinsics: https://learn.microsoft.com/en-us/cpp/intrinsics/cpuid-cpuidex
// GCC/Clang built-in: https://gcc.gnu.org/onlinedocs/gcc/x86-Built-in-Functions.html
// Operating system check: Intel 64 and IA-32 Architectures Software Developer's Manual,
// Volume 1, section 14.3 (253665-093US, September 2026)

#if defined(_MSC_VER) && defined(_M_X64)

#include <array>
#include <bitset>
#include <intrin.h>
#include <vector>

namespace {
    struct CPUFlags {
        std::bitset<32> f_7_EBX_;
        std::bitset<32> f_1_ECX_;
    };

    CPUFlags read_cpu_flags() {
        CPUFlags flags;
        std::array<int, 4> cpui;
        // Calling __cpuid with 0x0 as the function_id argument
        // gets the number of the highest valid function ID.
        __cpuid(cpui.data(), 0);
        int nIds_ = cpui[0];

        // load bitset with flags for function 0x00000001
        if (nIds_ >= 1) {
            __cpuidex(cpui.data(), 1, 0);
            flags.f_1_ECX_ = static_cast<unsigned>(cpui[2]);
        }
        // load bitset with flags for function 0x00000007
        if (nIds_ >= 7) {
            __cpuidex(cpui.data(), 7, 0);
            flags.f_7_EBX_ = static_cast<unsigned>(cpui[1]);
        }
        return flags;
    }

    // True if the CPU has AVX and the operating system saves the AVX registers.
    bool avx_enabled(const CPUFlags& flags) {
        const bool osxsave = flags.f_1_ECX_[27];
        const bool avx = flags.f_1_ECX_[28];
        return osxsave && avx && (_xgetbv(0) & 0x6U) == 0x6U;
    }
} // namespace

#endif

bool cppdsp::cpu_supports_avx2() {

#if defined(_MSC_VER) && defined(_M_X64)
    const CPUFlags flags = read_cpu_flags();

    return avx_enabled(flags) && flags.f_7_EBX_[5];

#elif defined(__x86_64__)
    return __builtin_cpu_supports("avx2");
#else
    return false;
#endif
}

bool cppdsp::cpu_supports_fma() {

#if defined(_MSC_VER) && defined(_M_X64)
    const CPUFlags flags = read_cpu_flags();
    return avx_enabled(flags) && flags.f_1_ECX_[12];

#elif defined(__x86_64__)
    return __builtin_cpu_supports("fma");
#else
    return false;
#endif
}