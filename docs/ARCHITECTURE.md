# Architecture

Linux Gaming Diagnostics is a single C++17/Qt Quick executable. `Backend` owns I/O and exposes state to QML. `Main.qml` owns layout and confirmation. The shared Omarchy scaffold supplies theme and translation support. CMake builds the executable and a Qt Test target. There is no privileged helper or background service.

Current external boundary: Optional Steam, Wine, Vulkan tools and graphics utilities. UI actions call only documented local commands or loopback APIs. See SECURITY.md before expanding this boundary.
