(cd "$(git rev-parse --show-toplevel)" && git apply --3way <<'EOF'
diff --git a/um/driver.h b/um/driver.h
--- a/um/driver.h
+++ b/um/driver.h
@@ -1,142 +1,179 @@
-#pragma once
-
-#include <Windows.h>
-#include <TlHelp32.h>
-#include <cstdint>
-uintptr_t virtualaddy;
-
-#define IoRead CTL_CODE(FILE_DEVICE_UNKNOWN, 0x1763, METHOD_BUFFERED, FILE_SPECIAL_ACCESS)
-#define IoBase CTL_CODE(FILE_DEVICE_UNKNOWN, 0x1769, METHOD_BUFFERED, FILE_SPECIAL_ACCESS)
-#define PaysonSecurity 0x83B6FB9
-
-typedef struct _rw {
-	INT32 security;
-	INT32 process_id;
-	ULONGLONG address;
-	ULONGLONG buffer;
-	ULONGLONG size;
-	BOOLEAN write;
-} rw, * prw;
-
-typedef struct _ba {
-	INT32 security;
-	INT32 process_id;
-	ULONGLONG* address;
-} ba, * pba;
-
-typedef struct _ga {
-	INT32 security;
-	ULONGLONG* address;
-} ga, * pga;
-
-namespace t1drv {
-	HANDLE DriverHandle;
-	INT32 ProcessIdentifier;
-
-	bool Init() {
-		DriverHandle = CreateFileW((L"\\\\.\\\qazwsxedcrfvtgbyhnujmiklop12345-67890"), GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING, 0, NULL);
-
-		if (!DriverHandle || (DriverHandle == INVALID_HANDLE_VALUE))
-			return false;
-
-		return true;
-	}
-
-	void ReadPhysical(PVOID address, PVOID buffer, DWORD size) {
-		_rw arguments = { 0 };
-
-		arguments.security = PaysonSecurity;
-		arguments.address = (ULONGLONG)address;
-		arguments.buffer = (ULONGLONG)buffer;
-		arguments.size = size;
-		arguments.process_id = ProcessIdentifier;
-		arguments.write = FALSE;
-
-		DeviceIoControl(DriverHandle, IoRead, &arguments, sizeof(arguments), nullptr, NULL, NULL, NULL);
-	}
-
-	uintptr_t GetBaseAddress() {
-		uintptr_t image_address = { NULL };
-		_ba arguments = { NULL };
-
-		arguments.security = PaysonSecurity;
-		arguments.process_id = ProcessIdentifier;
-		arguments.address = (ULONGLONG*)&image_address;
-
-		DeviceIoControl(DriverHandle, IoBase, &arguments, sizeof(arguments), nullptr, NULL, NULL, NULL);
-
-		return image_address;
-	}
-
-	INT32 FindProcessID(LPCTSTR process_name) {
-		PROCESSENTRY32 pt;
-		HANDLE hsnap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
-		pt.dwSize = sizeof(PROCESSENTRY32);
-		if (Process32First(hsnap, &pt)) {
-			do {
-				if (!lstrcmpi(pt.szExeFile, process_name)) {
-					CloseHandle(hsnap);
-					ProcessIdentifier = pt.th32ProcessID;
-					return pt.th32ProcessID;
-				}
-			} while (Process32Next(hsnap, &pt));
-		}
-		CloseHandle(hsnap);
-
-		return { NULL };
-	}
-}
-
-template <typename T>
-T read(uint64_t address) {
-	T buffer{ };
-	t1drv::ReadPhysical((PVOID)address, &buffer, sizeof(T));
-	return buffer;
-}
-
-bool IsValid(const uint64_t adress)
-{
-	if (adress <= 0x400000 || adress == 0xCCCCCCCCCCCCCCCC || reinterpret_cast<void*>(adress) == nullptr || adress >
-		0x7FFFFFFFFFFFFFFF) {
-		return false;
-	}
-	return true;
-}
-template<typename T>
-bool ReadArray(uintptr_t address, T out[], size_t len)
-{
-	for (size_t i = 0; i < len; ++i)
-	{
-		out[i] = read<T>(address + i * sizeof(T));
-	}
-	return true; // you can add additional checks to verify successful reads
-}
-
-template<typename T>
-bool ReadArray2(uint64_t address, T* out, size_t len)
-{
-	if (!t1drv::DriverHandle || t1drv::DriverHandle == INVALID_HANDLE_VALUE)
-	{
-		if (!t1drv::Init())
-		{
-			return false;
-		}
-	}
-
-	if (!out || len == 0)
-	{
-		return false;
-	}
-
-	for (size_t i = 0; i < len; ++i)
-	{
-		if (!IsValid(address + i * sizeof(T)))
-		{
-			return false;
-		}
-
-		out[i] = read<T>(address + i * sizeof(T));
-	}
-	return true;
-}
-
+#pragma once
+
+#include <Windows.h>
+#include <TlHelp32.h>
+#include <cstdint>
+uintptr_t virtualaddy;
+
+#define IoRead CTL_CODE(FILE_DEVICE_UNKNOWN, 0x1363, METHOD_BUFFERED, FILE_SPECIAL_ACCESS)
+#define IoBase CTL_CODE(FILE_DEVICE_UNKNOWN, 0x1369, METHOD_BUFFERED, FILE_SPECIAL_ACCESS)
+#define IoModule CTL_CODE(FILE_DEVICE_UNKNOWN, 0x1370, METHOD_BUFFERED, FILE_SPECIAL_ACCESS)
+#define PaysonSecurity 0x85F8AC8
+
+typedef struct _rw {
+	INT32 security;
+	INT32 process_id;
+	ULONGLONG address;
+	ULONGLONG buffer;
+	ULONGLONG size;
+	BOOLEAN write;
+} rw, * prw;
+
+typedef struct _ba {
+	INT32 security;
+	INT32 process_id;
+	ULONGLONG* address;
+} ba, * pba;
+
+typedef struct _mod_req {
+    INT32 security;
+    INT32 process_id;
+    WCHAR module_name[260];
+    ULONGLONG* address; // out
+} mod_req, * pmod_req;
+
+namespace t1drv {
+	HANDLE DriverHandle;
+	INT32 ProcessIdentifier;
+
+	bool Init() {
+        // Matches kernel symbolic link: "\\DosDevices\\{sdfjkn4e78hhsjk-sdfjnas78adasd}" -> "\\\\.\\{sdfjkn4e78hhsjk-sdfjnas78adasd}"
+        DriverHandle = CreateFileW(L"\\\\.\\{sdfjkn4e78hhsjk-sdfjnas78adasd}", GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING, 0, NULL);
+
+		if (!DriverHandle || (DriverHandle == INVALID_HANDLE_VALUE))
+			return false;
+
+		return true;
+	}
+
+    void ReadPhysical(PVOID address, PVOID buffer, DWORD size) {
+		_rw arguments = { 0 };
+
+		arguments.security = PaysonSecurity;
+		arguments.address = (ULONGLONG)address;
+		arguments.buffer = (ULONGLONG)buffer;
+		arguments.size = size;
+		arguments.process_id = ProcessIdentifier;
+		arguments.write = FALSE;
+
+		DeviceIoControl(DriverHandle, IoRead, &arguments, sizeof(arguments), nullptr, NULL, NULL, NULL);
+	}
+
+    void WritePhysical(PVOID address, PVOID buffer, DWORD size) {
+        _rw arguments = { 0 };
+
+        arguments.security = PaysonSecurity;
+        arguments.address = (ULONGLONG)address;
+        arguments.buffer = (ULONGLONG)buffer;
+        arguments.size = size;
+        arguments.process_id = ProcessIdentifier;
+        arguments.write = TRUE;
+
+        DeviceIoControl(DriverHandle, IoRead, &arguments, sizeof(arguments), nullptr, NULL, NULL, NULL);
+    }
+
+	uintptr_t GetBaseAddress() {
+		uintptr_t image_address = { NULL };
+		_ba arguments = { NULL };
+
+		arguments.security = PaysonSecurity;
+		arguments.process_id = ProcessIdentifier;
+		arguments.address = (ULONGLONG*)&image_address;
+
+		DeviceIoControl(DriverHandle, IoBase, &arguments, sizeof(arguments), nullptr, NULL, NULL, NULL);
+
+		return image_address;
+	}
+
+    uintptr_t GetModuleBase(const wchar_t* moduleName) {
+        if (!moduleName) return 0;
+
+        mod_req arguments{};
+        arguments.security = PaysonSecurity;
+        arguments.process_id = ProcessIdentifier;
+        wcsncpy_s(arguments.module_name, moduleName, _TRUNCATE);
+        ULONGLONG out = 0;
+        arguments.address = &out;
+
+        DeviceIoControl(DriverHandle, IoModule, &arguments, sizeof(arguments), nullptr, NULL, NULL, NULL);
+        return static_cast<uintptr_t>(out);
+    }
+
+    INT32 FindProcessID(LPCTSTR process_name) {
+		PROCESSENTRY32 pt;
+		HANDLE hsnap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
+		pt.dwSize = sizeof(PROCESSENTRY32);
+		if (Process32First(hsnap, &pt)) {
+			do {
+				if (!lstrcmpi(pt.szExeFile, process_name)) {
+					CloseHandle(hsnap);
+					ProcessIdentifier = pt.th32ProcessID;
+					return pt.th32ProcessID;
+				}
+			} while (Process32Next(hsnap, &pt));
+		}
+		CloseHandle(hsnap);
+
+		return { NULL };
+	}
+}
+
+template <typename T>
+T read(uint64_t address) {
+	T buffer{ };
+	t1drv::ReadPhysical((PVOID)address, &buffer, sizeof(T));
+	return buffer;
+}
+
+template <typename T>
+void write(uint64_t address, const T& value) {
+    T temp = value;
+    t1drv::WritePhysical((PVOID)address, &temp, sizeof(T));
+}
+
+bool IsValid(const uint64_t adress)
+{
+	if (adress <= 0x400000 || adress == 0xCCCCCCCCCCCCCCCC || reinterpret_cast<void*>(adress) == nullptr || adress >
+		0x7FFFFFFFFFFFFFFF) {
+		return false;
+	}
+	return true;
+}
+template<typename T>
+bool ReadArray(uintptr_t address, T out[], size_t len)
+{
+	for (size_t i = 0; i < len; ++i)
+	{
+		out[i] = read<T>(address + i * sizeof(T));
+	}
+	return true; // you can add additional checks to verify successful reads
+}
+
+template<typename T>
+bool ReadArray2(uint64_t address, T* out, size_t len)
+{
+	if (!t1drv::DriverHandle || t1drv::DriverHandle == INVALID_HANDLE_VALUE)
+	{
+		if (!t1drv::Init())
+		{
+			return false;
+		}
+	}
+
+	if (!out || len == 0)
+	{
+		return false;
+	}
+
+	for (size_t i = 0; i < len; ++i)
+	{
+		if (!IsValid(address + i * sizeof(T)))
+		{
+			return false;
+		}
+
+		out[i] = read<T>(address + i * sizeof(T));
+	}
+	return true;
+}
+
EOF
)
