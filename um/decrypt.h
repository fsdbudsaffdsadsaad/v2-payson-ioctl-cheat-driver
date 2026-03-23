#pragma once

#include <cstdint>
#include "memory.hpp"
#include "offset.h"

namespace Decrypt {

    inline uintptr_t Il2cppGetHandle(int32_t objectHandleId) {
        if (objectHandleId <= 0) {
            return 0;
        }

        const uint64_t rdi_1 = static_cast<uint64_t>(objectHandleId >> 3);
        const uint64_t rcx_1 = static_cast<uint64_t>((objectHandleId & 7) - 1);

        const uintptr_t gameAssembly =
            mem::find_image(); // falls back to module lookup in your memory layer
        if (!gameAssembly) {
            return 0;
        }

        const uintptr_t handleTable =
            (rcx_1 * 0x28) + gameAssembly + offsets::globals::il2cpp_handle_base;
        const uintptr_t objectArray = read<uintptr_t>(handleTable + 0x8) + (rdi_1 << 3);

        if (read<uint8_t>(handleTable + 0x14) > 1) {
            return read<uintptr_t>(objectArray);
        }

        const uint32_t value = read<uint32_t>(objectArray);
        return static_cast<uintptr_t>(~value);
    }

    inline uint64_t BaseNetworkableKey(uint64_t address) {
        uint32_t v33[3]{};
        uint32_t* rdx = v33;

        v33[0] = read<uint32_t>(address + 0x18);

        uint32_t r8d = 2;
        do {
            uint32_t eax = *rdx;
            rdx = reinterpret_cast<uint32_t*>(reinterpret_cast<uintptr_t>(rdx) + 4);
            eax ^= 0x8099F03B;
            eax += 0xD170F063;
            uint32_t ecx = eax;
            eax <<= 0x0B;
            ecx >>= 0x15;
            ecx |= eax;
            ecx += 0x179959E1;
            *(rdx - 1) = ecx;
            --r8d;
        } while (r8d);

        return Il2cppGetHandle(static_cast<int32_t>(v33[0]));
    }

    inline uint64_t DecryptList(uint64_t address) {
        uint32_t v35[3]{};
        uint32_t* rdx = v35;
        v35[0] = read<uint32_t>(address + 0x18);

        uint32_t r8d = 2;
        do {
            uint32_t ecx = *rdx;
            rdx = reinterpret_cast<uint32_t*>(reinterpret_cast<uintptr_t>(rdx) + 4);
            ecx ^= 0xFDB6056B;
            uint32_t eax = ecx;
            ecx <<= 0x06;
            eax >>= 0x1A;
            eax |= ecx;
            eax += 0xC2BF6C0D;
            ecx = eax;
            eax <<= 0x0B;
            ecx >>= 0x15;
            ecx |= eax;
            *(rdx - 1) = ecx;
            --r8d;
        } while (r8d);

        return Il2cppGetHandle(static_cast<int32_t>(v35[0]));
    }

    inline uintptr_t decrypt_cl_active_item(uintptr_t a1) {
        if (!a1) {
            return 0;
        }

        uintptr_t rax = a1;
        auto* rdx = reinterpret_cast<uint32_t*>(&rax);

        for (int i = 0; i < 2; ++i) {
            uint32_t eax = *rdx;
            rdx = reinterpret_cast<uint32_t*>(reinterpret_cast<uintptr_t>(rdx) + 4);

            eax ^= 0xA399A175;

            uint32_t ecx = eax;
            eax <<= 0x1A;
            ecx >>= 6;
            ecx |= eax;

            ecx -= 0x103D3A2B;
            ecx ^= 0x68D9648C;

            *(rdx - 1) = ecx;
        }

        return rax;
    }

    inline uintptr_t decrypt_player_inventory(uintptr_t a1) {
        if (!a1) {
            return 0;
        }

        uintptr_t rax = read<uintptr_t>(a1 + 0x18);
        if (!rax) {
            return 0;
        }

        auto* rdx = reinterpret_cast<uint32_t*>(&rax);

        for (int i = 0; i < 2; ++i) {
            uint32_t ecx = *rdx;
            uint32_t eax = *rdx;
            rdx = reinterpret_cast<uint32_t*>(reinterpret_cast<uintptr_t>(rdx) + 4);

            eax <<= 9;
            ecx >>= 0x17;
            ecx |= eax;
            ecx ^= 0x6D74614B;

            eax = ecx;
            ecx <<= 0x0F;
            eax >>= 0x11;
            eax |= ecx;

            *(rdx - 1) = eax;
        }

        return Il2cppGetHandle(static_cast<int32_t>(rax));
    }

    inline uintptr_t get_player_eyes(uintptr_t a1) {
        if (!a1) {
            return 0;
        }

        uintptr_t rax = read<uintptr_t>(a1 + 0x18);
        if (!rax) {
            return 0;
        }

        auto* rdx = reinterpret_cast<uint32_t*>(&rax);

        for (int i = 0; i < 2; ++i) {
            uint32_t ecx = *rdx;
            rdx = reinterpret_cast<uint32_t*>(reinterpret_cast<uintptr_t>(rdx) + 4);

            ecx ^= 0xFDB6056B;

            uint32_t eax = ecx;
            ecx <<= 6;
            eax >>= 0x1A;
            eax |= ecx;
            eax += 0xC2BF6C0D;

            ecx = eax;
            eax <<= 0x0B;
            ecx >>= 0x15;
            ecx |= eax;

            *(rdx - 1) = ecx;
        }

        return Il2cppGetHandle(static_cast<int32_t>(rax));
    }
}
