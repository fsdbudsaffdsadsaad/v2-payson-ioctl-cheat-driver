
+#include <iostream>
+#include "driver.h"
+
+using namespace std;
+
+auto main() -> void
+{
+	SetConsoleTitleA("usermode - Payson's ioctl base");
+	if (!t1drv::Init()) {
+		system("color 2");
+		cout << "\n driver communications not initialized.\n";
+	}
+
+    // Attach to Rust client process
+    t1drv::ProcessIdentifier = t1drv::FindProcessID("rustclient.exe");
+	
+    virtualaddy = t1drv::GetBaseAddress();
+    cout << "RustClient BaseAddress -> " << std::hex << virtualaddy << "\n";
+
+    // Query GameAssembly.dll base
+    auto gameassembly = t1drv::GetModuleBase(L"GameAssembly.dll");
+    cout << "GameAssembly.dll Base -> " << std::hex << gameassembly << "\n";
+
+	/*
+	*
+	* Example Handling
+	*
+	* 	read<__int64>(vaworld);
+	*	read<uintptr_t>(pointer->uworld + offsets::gameinstance);
+	* 
+	*/
+
+	cin.get();
+}
EOF
)
