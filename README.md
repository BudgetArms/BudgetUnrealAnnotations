# BudgetUnrealAnnotations


# Tutorial

Download GCC 16.2 or higher:
- https://github.com/niXman/mingw-builds-binaries releases.
- Should start with 'x86-64' and contain ucrt in the file name
- Extract it, and you should see a folder 'mingw64' which contains the following folders:
- - lib, share, bin, include, etc, opt, x86_64-w64-mingw32, and more

Add a compiler (sometimes called a toolchain) in your IDE and set it to the mingw64 path.
Make sure you never delete this folder, so put it somewhere u won't delete it, you can also rename the folder.

If using Windows:
- Add the 'bin' folder to the enviroment variable's Path for ease of use (e.g. bc using Visual Studio)

Then compile the CMakeList file, make sure you have CMake 4.3 or higher