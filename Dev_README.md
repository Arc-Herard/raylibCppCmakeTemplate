original template source: https://github.com/SasLuca/raylib-cmake-template
(this version is edited for modern standards and to work with Zed, no heavy IDE needed (aka Visual Slop)) - archie

+ GIT_SHALLOW true (CMakeLists.txt, to make sure the cloned repository only contains the latest commits)

[useful notes]
also read the Template_Readme.md for more information on the original template.

# terminal commands (used on windows powershell but should work on linux and macOS)
removes and cleans the build directory: cmake -E rm -rf build
## build instructions
to use Ninja(cmake backend) and clang(llvm c compiler) instead of VS2022 & MSVC/gcc (recommeded): cmake -B build -G "Unix Makefiles" -DCMAKE_C_COMPILER=clang -DCMAKE_CXX_COMPILER=clang++

Build config: cmake -B build 

subsequent builds: cmake --build build

run the executable: ./build/game
