# C++ Win32 GUI Calculator (CMake)

This project is a small, self-contained calculator implemented in C++ with a native Win32 GUI and a separate calculator core library.

Features
- Infix expression evaluation: +, -, *, / and parentheses
- Win32 GUI with buttons and a display
- Memory functions: MC / MR / M+ / M-
- Built with CMake (a MinGW preset is included in `CMakePresets.json`)
- Unit test (simple test binary) integrated with CTest

Why no console appears when you double-click the exe?
- The GUI binary is built using the `WIN32` subsystem in CMake which creates a Windows GUI application (no console attached). Double-clicking `cobaCMae.exe` will open the GUI window directly.

Quick build & run (MinGW preset)
1. Configure and build using the preset (from project root):

```powershell
cmake --preset "GCC 6.3.0 mingw32"
cmake --build "out/build/GCC 6.3.0 mingw32" -j 2
```

2. Run unit tests (CTest):

```powershell
cd "out/build/GCC 6.3.0 mingw32"
ctest -V
```

3. Launch the GUI app by double-clicking the executable:

```
out/build/GCC 6.3.0 mingw32/cobaCMae.exe
```

Debugging tips
- Visual Studio: Open the folder in Visual Studio or use the generated solution if you configure with an MSVC generator. Set the `cobaCMae` target and start debugging (F5). The app is built as a Windows GUI target so Visual Studio will attach the debugger without a console.
- VS Code + CMake Tools: Use the CMake Tools extension, choose the `cobaCMae` target, then start debugging.
- MinGW/gdb: If using MinGW toolchain, you can use `gdb` to run or attach to the `cobaCMae.exe` for debugging, or create a `launch.json` that uses the `gdb` debugger for launch/attach.

Next steps / suggestions
- Add localized UI text and better layout sizing for arbitrary DPI.
- Add more robust parsing (functions, constants) or a tokenized history feature.

If you'd like, I can:
- Add a VS Code `launch.json` that starts the GUI under gdb for step-debugging
- Improve the UI layout (bigger font, proportional layout) and add keyboard input support
