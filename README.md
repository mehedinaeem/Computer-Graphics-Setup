# Computer Graphics Setup for Code::Blocks

[![Windows](https://img.shields.io/badge/platform-Windows-0078D6?logo=windows&logoColor=white)](https://www.microsoft.com/windows)
[![C++](https://img.shields.io/badge/language-C%2B%2B-00599C?logo=cplusplus&logoColor=white)](https://isocpp.org/)
[![Code::Blocks](https://img.shields.io/badge/IDE-Code%3A%3ABlocks-2D2D2D)](https://www.codeblocks.org/)
[![GCC](https://img.shields.io/badge/compiler-GCC%2014.2.0-A42E2B?logo=gnu&logoColor=white)](https://gcc.gnu.org/)

A beginner-friendly guide for configuring 64-bit WinBGIm graphics programs in
Code::Blocks on Windows.

> **Important licensing note:** The upstream WinBGIm-64 v1.0.1 release does
> not state a redistribution license or include a license notice. For that
> reason, the local library copies are retained for setup testing but are not
> staged or served through public raw-file links. Download them from the
> [official v1.0.1 release](https://github.com/ahmedshakill/WinBGIm-64/releases/tag/v1.0.1).
> See [THIRD-PARTY-NOTICES.md](THIRD-PARTY-NOTICES.md).

## Downloads

Use the official release page for the matching files:

- **[Download `graphics.h`](https://github.com/ahmedshakill/WinBGIm-64/releases/tag/v1.0.1)**
- **[Download `libbgi.a`](https://github.com/ahmedshakill/WinBGIm-64/releases/tag/v1.0.1)**
- **[Download both files from the official release](https://github.com/ahmedshakill/WinBGIm-64/releases/tag/v1.0.1)** *(recommended)*

The Code::Blocks installer is compressed to reduce transfer size. It is larger
than GitHub's 100 MiB individual-file limit, so it is prepared as a GitHub
Release asset rather than a normal repository file:

- **[Download the compressed Code::Blocks installer](https://github.com/mehedinaeem/Computer-Graphics-Setup/releases/latest/download/codeblocks-25.03mingw-setup.zip)**

After downloading the ZIP, right-click it in File Explorer and choose
**Extract All**, or open PowerShell in its folder and run:

```powershell
Expand-Archive .\codeblocks-25.03mingw-setup.zip .\codeblocks-installer
```

Open the extracted folder and run `codeblocks-25.03mingw-setup.exe` to begin
installation. Do not run the installer directly from inside the ZIP.

To download this entire repository, open the GitHub page, select **Code**,
then select **Download ZIP**.

## Contents

- [Before you begin](#before-you-begin)
- [Step 1: Download Code::Blocks](#step-1-download-codeblocks)
- [Step 2: Install Code::Blocks](#step-2-install-codeblocks)
- [Step 3: Download the graphics library](#step-3-download-the-graphics-library)
- [Step 4: Copy the library files](#step-4-copy-the-library-files)
- [Step 5: Configure the compiler](#step-5-configure-the-compiler)
- [Step 6: Test normal C++](#step-6-test-normal-c)
- [Step 7: Configure graphics linker settings](#step-7-configure-graphics-linker-settings)
- [Step 8: Test the graphics setup](#step-8-test-the-graphics-setup)
- [Step 9: Verify the compiler using CMD](#step-9-verify-the-compiler-using-cmd)
- [Step 10: Troubleshooting](#step-10-troubleshooting)
- [Expected output](#expected-output)
- [Credits](#credits)

## Before you begin

This guide uses the 64-bit MinGW toolchain installed by Code::Blocks. Do not
mix 32-bit and 64-bit versions of `graphics.h` and `libbgi.a`. An existing
MinGW installation can remain installed, but Code::Blocks must be configured
to use the MinGW directory shown below.

## Step 1: Download Code::Blocks

1. Open the [official Code::Blocks binaries page](https://www.codeblocks.org/downloads/binaries/).
2. Under **Microsoft Windows (64 bit, default)**, select
   `codeblocks-25.03mingw-setup.exe`.

Choose the installer containing **MinGW**. It includes the GCC C and C++
compiler, linker, headers, and tools required to build programs. The installer
without MinGW is only suitable when a compatible compiler is already installed
and correctly configured.

## Step 2: Install Code::Blocks

1. Run the downloaded installer.
2. Select **Full** installation.
3. Keep all components selected, including **MinGW Compiler Suite**.
4. Keep the default directory: `C:\Program Files\CodeBlocks`.
5. Complete the installation.

If an old Code::Blocks installation causes problems, uninstall that IDE first.
Do not delete your C++ programs or unrelated MinGW installations unless you
know they are no longer needed.

## Step 3: Download the graphics library

Download the matching 64-bit WinBGIm files from the
[original WinBGIm-64 v1.0.1 release](https://github.com/ahmedshakill/WinBGIm-64/releases/tag/v1.0.1).
The release is credited to its original author and contributors; do not mix
files from unrelated WinBGIm builds.

## Step 4: Copy the library files

In File Explorer, paste each path into the address bar:

- Copy `graphics.h` to `C:\Program Files\CodeBlocks\MinGW\include`.
- Copy `libbgi.a` to `C:\Program Files\CodeBlocks\MinGW\lib`.

Windows may ask for administrator permission because `Program Files` is
protected. Confirm the prompt, then verify that each file is in the correct
folder.

## Step 5: Configure the compiler

Open Code::Blocks and select **Settings → Compiler → Toolchain executables**.
Select **GNU GCC Compiler** and set the compiler installation directory to:
`C:\Program Files\CodeBlocks\MinGW`.

Confirm these executable names:

| Setting | Value |
| --- | --- |
| C compiler | `gcc.exe` |
| C++ compiler | `g++.exe` |
| Linker for dynamic libs | `g++.exe` |
| Linker for static libs | `ar.exe` |
| Resource compiler | `windres.exe` |
| Make program | `mingw32-make.exe` |

## Step 6: Test normal C++

Before configuring graphics, open `examples/hello_world.cpp` or create a new
file with this code:

```cpp
#include <iostream>
using namespace std;

int main()
{
    cout << "Hello World!";
    return 0;
}
```

Save it as `hello_world.cpp`, then press **F9**. The program should build and
print `Hello World!` in the console. Fix a normal compiler problem before
continuing to graphics configuration.

## Step 7: Configure graphics linker settings

Open **Settings → Compiler → Linker settings**.

Under the left-side **Link libraries** box, click **Add** and enter these
library names individually, in this order:

```text
bgi
gdi32
comdlg32
uuid
oleaut32
ole32
```

Under the right-side **Other linker options** box, enter:

```text
-static
```

The two boxes should look like this:

```text
+-----------------------------+  +-----------------------------+
| Link libraries              |  | Other linker options        |
|-----------------------------|  |-----------------------------|
| bgi                         |  | -static                     |
| gdi32                       |  |                             |
| comdlg32                    |  |                             |
| uuid                        |  |                             |
| oleaut32                    |  |                             |
| ole32                       |  |                             |
+-----------------------------+  +-----------------------------+
```

Click **OK**. If Code::Blocks asks to enable compiler flags, click **Yes**.
In the tested installation, `-static` resolved Windows application error
`0xc000007b`.

## Step 8: Test the graphics setup

Open `examples/graphics_test.cpp`, save it, and press **F9**:

```cpp
#include <graphics.h>
#include <conio.h>

int main()
{
    int gd = DETECT, gm;
    initgraph(&gd, &gm, (char*)"");

    line(100, 100, 300, 100);
    circle(200, 250, 80);
    rectangle(350, 150, 500, 300);

    getch();
    closegraph();

    return 0;
}
```

Expected result: a black Windows BGI graphics window containing a white line,
circle, and rectangle. Press a key to close it.

## Step 9: Verify the compiler using CMD

Open Command Prompt and run:

```cmd
"C:\Program Files\CodeBlocks\MinGW\bin\g++.exe" --version
```

```cmd
"C:\Program Files\CodeBlocks\MinGW\bin\g++.exe" -dumpmachine
```

The tested setup reports GCC `14.2.0` and architecture
`x86_64-w64-mingw32`. Your installed version may differ.

From the directory containing `graphics_test.cpp`, run:

```cmd
"C:\Program Files\CodeBlocks\MinGW\bin\g++.exe" graphics_test.cpp -o graphics_test.exe -static -lbgi -lgdi32 -lcomdlg32 -luuid -loleaut32 -lole32
```

## Step 10: Troubleshooting

| Message or symptom | Check and fix |
| --- | --- |
| `graphics.h: No such file` | Put `graphics.h` in the active toolchain's `MinGW\include` folder. |
| `cannot find -lbgi` | Put `libbgi.a` in the matching `MinGW\lib` folder and confirm the toolchain path. |
| `undefined reference to initgraph` | Add `bgi` and the Windows libraries in the order shown above. |
| `undefined reference to circle` | Use the matching WinBGIm `graphics.h` and `libbgi.a`; do not mix releases. |
| `undefined reference to closegraph` | Confirm `bgi` is linked and rebuild after saving linker settings. |
| Windows error `0xc000007b` | Add `-static` under **Other linker options**; this resolved it in the tested installation. |
| Compiler not found | Recheck **Toolchain executables** and `C:\Program Files\CodeBlocks\MinGW`. |
| 32-bit/64-bit mismatch | Use a 64-bit MinGW compiler with the 64-bit WinBGIm release. |
| Old/new MinGW conflict | Configure Code::Blocks explicitly and inspect the Build log for the actual executable path. |
| Normal C++ does not run | Reinstall the MinGW-containing Code::Blocks installer or correct the toolchain before adding graphics. |

Open **View → Logs → Build log** to see the exact compiler and linker command.
If global settings are unsuitable, create a **C++ Console Application** project,
then configure the same libraries and `-static` under that project's
**Build options → Linker settings**.

## Screenshots

The `screenshots/` directory is reserved for real screenshots. No placeholder
or fabricated images are included. Add screenshots only after capturing them
from your own installation, then link them here.

## Credits

- [Code::Blocks](https://www.codeblocks.org/) project and contributors.
- [MinGW-w64](https://www.mingw-w64.org/) developers.
- [WinBGIm-64 v1.0.1](https://github.com/ahmedshakill/WinBGIm-64/releases/tag/v1.0.1), including its original authors and contributors.

## Author

**Naeem Hasan Md Mehedi**  
Department of Computer Science and Engineering  
Jatiya Kabi Kazi Nazrul Islam University, Bangladesh  
[Portfolio](https://mehedinaeem.dev) · [GitHub](https://github.com/mehedinaeem)
# Computer-Graphics-Setup
# Computer-Graphics-Setup
