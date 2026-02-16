# Real-Time Rendering

## Assignment #4 - Mipmapping

TBD

## Development Environment Setup

### Get this project up and running with `CMake` + `vcpkg`

```powershell
# Configure with CMake

## adjust the vcpkg path to be the same as your system's path for vcpkg
cmake -S . -B build -A x64 -DCMAKE_TOOLCHAIN_FILE="C:/vcpkg/scripts/buildsystems/vcpkg.cmake" -DVCPKG_TARGET_TRIPLET=x64-windows

# Build the project
cmake --build build --config Release

# Run the executable
.\build\Release\mipmaps.exe
```

### Getting all files in one text file

```powershell
cd src
dir_print . --omit assets --export code.txt
```

### Cleaning up the `build` directory

```powershell
cd build
cmake --build . --config Release --clean-first
```
