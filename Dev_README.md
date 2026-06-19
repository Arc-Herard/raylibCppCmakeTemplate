original template source: https://github.com/SasLuca/raylib-cmake-template
(this version is edited for modern standards and to work with Zed, no heavy IDE needed (aka Visual Slop)) - archie

# [useful notes]
also read the Template_Readme.md for more information on the original template.
# commands (used on windows powershell but should work on linux and macOS, proceed with caution and know your machine)
removes and cleans the build directory: 
``` powershell
cmake -E rm -rf build
```
## build instructions for desktop
(make sure to install Ninja: https://github.com/ninja-build/ninja/releases).
to use Ninja(cmake backend) and clang(llvm c compiler) instead of VS2022 & MSVC/gcc (recommeded): 
``` powershell
cmake -B build -G "Ninja" -DCMAKE_C_COMPILER=clang -DCMAKE_CXX_COMPILER=clang++
```
subsequent builds:
``` powershell
cmake --build build
```
run the executable: 
```powershell
./build/game
```
## build instructions for web
main structure from: https://www.raylib.com/examples/core/loader.html?name=core_window_web
used shell.html as the shell template for the index.html

make sure to install emscripten: https://emscripten.org/docs/getting_started/downloads.html
(just follow the instructions, 'Recommend using edge to read the docs as i experienced issues with chrome' - arc)

make sure to set the EMSDK environment variable in current terminal session: 
cd c:/Path/to/emsdk (change with the actual installation path).
then: ./emsdk activate latest

then cd into the project directory: cd c:/Path/to/pet_game (change with the actual project path)

### 1. Clear build directory
cmake -E rm -rf build

### 2. Clean Rebuild with Emscripten parameters
cmake -B build -G "Ninja" -DCMAKE_TOOLCHAIN_FILE="C:/Users/Archie/emsdk/upstream/emscripten/cmake/Modules/Platform/Emscripten.cmake" -DPLATFORM=Web

### 3. Build production packages
cmake --build build

### 4. zip
cd build
#### then..
Compress-Archive -Path index.html, game.js, game.wasm, game.data -DestinationPath game.zip

## basic git flow
### Submit changes:
#### Pull latest changes before anything else, prevents conflicts 

1 - git add .

2 - git commit -m "changes"

3 - git pull origin main

4 - git push origin main

#### to confirm merges (prompted to add a message to explain the merge):
- press ESC and type: :wq

# using just is recommended (automates most commands used in this project): https://just.systems/man/en/quick-start.html 
make sure to install it first or use the Justfile zed extension
## clean build
### Desktop
- just clean-build-desktop 
### Web
- just clean-build-web
### rebuild
- just build

## Submit changes to github using just:
- just git-submit "changes"


