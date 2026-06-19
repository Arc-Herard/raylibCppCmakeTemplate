# tested in a windows environment, should still work for others

clean-build-desktop:
  -cmake -E rm -rf build # fails silently if /build doesnt exist
  cmake -B build -G "Ninja" -DCMAKE_C_COMPILER=clang -DCMAKE_CXX_COMPILER=clang++
  build

clean-build-web:
  -cmake -E rm -rf build
  cmake -B build -G "Ninja" -DCMAKE_TOOLCHAIN_FILE="C:/Users/Archie/emsdk/upstream/emscripten/cmake/Modules/Platform/Emscripten.cmake" -DPLATFORM=Web
  build

build:
  cmake --build build

# ----- git ---------

git-submit changes:
  git add .
  git commit -m "{{changes}}"
  git pull
  git push


