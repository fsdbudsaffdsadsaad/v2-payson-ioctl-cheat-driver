#pragma once

#include <Windows.h>
#include <TlHelp32.h>
#include <cstdint>

inline uintptr_t virtualaddy = 0;

#define code_rw CTL_CODE(FILE_DEVICE_UNKNOWN, 0x1645, METHOD_BUFFERED, FILE_SPECIAL_ACCESS)
#define code_ba CTL_CODE(FILE_DEVICE_UNKNOWN, 0x1646, METHOD_BUFFERED, FILE_SPECIAL_ACCESS)
#define code_get_guarded_region CTL_CODE(FILE_DEVICE_UNKNOWN, 0x1647, METHOD_BUFFERED, FILE_SPECIAL_ACCESS)
#define code_security 0x85b3b69

typedef struct _rw {
    INT32 security;
    INT32 process_id;
    ULONGLONG address;
    ULONGLONG buffer;
    ULONGLONG size;
    BOOLEAN write;
} rw, *prw;

typedef struct _ba {
    INT32 security;
    INT32 process_id;
    ULONGLONG* address;
} ba, *pba;

typedef struct _ga {
    INT32 security;
    ULONGLONG* address;
} ga, *pga;

namespace mem {
    inline HANDLE driver_handle = INVALID_HANDLE_VALUE;
    inline INT32 process_id = 0;

    inline bool find_driver() {
        driver_handle = CreateFileW(
            L"\\\\.\\paysoniscoolio",
            GENERIC_READ | GENERIC_WRITE,
            FILE_SHARE_READ | FILE_SHARE_WRITE,
            nullptr,
            OPEN_EXISTING,
            0,
            nullptr
        );

        return driver_handle && driver_handle != INVALID_HANDLE_VALUE;
    }

    inline void read_physical(PVOID address, PVOID buffer, DWORD size) {
        _rw arguments = {};
        arguments.security = code_security;
        arguments.address = reinterpret_cast<ULONGLONG>(address);
        arguments.buffer = reinterpret_cast<ULONGLONG>(buffer);
        arguments.size = size;
        arguments.process_id = process_id;
        arguments.write = FALSE;

        DeviceIoControl(driver_handle, code_rw, &arguments, sizeof(arguments), nullptr, 0, nullptr, nullptr);
    }

    inline void write_physical(PVOID address, PVOID buffer, DWORD size) {
        _rw arguments = {};
        arguments.security = code_security;
        arguments.address = reinterpret_cast<ULONGLONG>(address);
        arguments.buffer = reinterpret_cast<ULONGLONG>(buffer);
        arguments.size = size;
        arguments.process_id = process_id;
        arguments.write = TRUE;

        DeviceIoControl(driver_handle, code_rw, &arguments, sizeof(arguments), nullptr, 0, nullptr, nullptr);
    }

    inline uintptr_t find_module(const wchar_t* module_name) {
        if (!process_id || !module_name) {
            return 0;
        }

        const HANDLE module_snapshot =
            CreateToolhelp32Snapshot(TH32CS_SNAPMODULE | TH32CS_SNAPMODULE32, process_id);
        if (module_snapshot == INVALID_HANDLE_VALUE) {
            return 0;
        }

        MODULEENTRY32W module_entry = {};
        module_entry.dwSize = sizeof(module_entry);

        if (Module32FirstW(module_snapshot, &module_entry)) {
            do {
                if (!lstrcmpiW(module_entry.szModule, module_name)) {
                    CloseHandle(module_snapshot);
                    return reinterpret_cast<uintptr_t>(module_entry.modBaseAddr);
                }
            } while (Module32NextW(module_snapshot, &module_entry));
        }

        CloseHandle(module_snapshot);
        return 0;
    }

    inline uintptr_t find_image() {
        uintptr_t image_address = 0;
        _ba arguments = {};

        arguments.security = code_security;
        arguments.process_id = process_id;
        arguments.address = reinterpret_cast<ULONGLONG*>(&image_address);

        DeviceIoControl(driver_handle, code_ba, &arguments, sizeof(arguments), nullptr, 0, nullptr, nullptr);

        // Fallback to user-mode module lookup if driver base query fails.
        if (!image_address) {
            image_address = find_module(L"GameAssembly.dll");
        }

        return image_address;
    }

    inline uintptr_t get_guarded_region() {
        uintptr_t guarded_region_address = 0;
        _ga arguments = {};

        arguments.security = code_security;
        arguments.address = reinterpret_cast<ULONGLONG*>(&guarded_region_address);

        DeviceIoControl(
            driver_handle,
            code_get_guarded_region,
            &arguments,
            sizeof(arguments),
            nullptr,
            0,
            nullptr,
            nullptr
        );

        return guarded_region_address;
    }

    inline INT32 find_process(LPCTSTR process_name) {
        PROCESSENTRY32 pt = {};
        const HANDLE hsnap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
        pt.dwSize = sizeof(PROCESSENTRY32);

        if (Process32First(hsnap, &pt)) {
            do {
                if (!lstrcmpi(pt.szExeFile, process_name)) {
                    CloseHandle(hsnap);
                    process_id = pt.th32ProcessID;
                    return pt.th32ProcessID;
                }
            } while (Process32Next(hsnap, &pt));
        }

        CloseHandle(hsnap);
        return 0;
    }
}

template <typename T>
inline T read(uint64_t address) {
    T buffer{};
    mem::read_physical(reinterpret_cast<PVOID>(address), &buffer, sizeof(T));
    return buffer;
}

template <typename T>
inline T write(uint64_t address, T buffer) {
    mem::write_physical(reinterpret_cast<PVOID>(address), &buffer, sizeof(T));
    return buffer;
}
