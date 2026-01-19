# Cockatiel local

```
⚠️⚠️⚠️  THIS HAS NOT BEEN TESTED ON WINDOWS, THIS IS LOOSELY APPLYING WHAT HAS BEEN DONE ON LINUX/MAC INCASE A PORT IS DESIRED AT SOME POINT (just use linux or mac and stop using an OS that treats you like trash) ⚠️⚠️⚠️
```


1. init system

for linux you need:
    cmake,
    build-essential,
    autoconf, 
    libtool, 
    pkg-config,
```bash
    sudo apt build-essential autoconf libtool pkg-config
```

for macos you need:
    cmake,
    autoconf,
    automake, 
    libtool,
    pkg-config,

ez cmd for mac:
```bash
    brew install autoconf automake libtool pkg-config
```

for win:
    cmake
```bash
    choco install cmake
```

2. clone the repo
```git clone --recurse-submodules -b v1.76.0 --depth 1 --shallow-submodules https://github.com/grpc/grpc```

on mac/linux:
```bash
cd grpc
mkdir -p cmake/build
pushd cmake/build
cmake -DgRPC_INSTALL=ON \
      -DgRPC_BUILD_TESTS=OFF \
      -DCMAKE_CXX_STANDARD=17 \
      -DCMAKE_INSTALL_PREFIX=$MY_INSTALL_DIR \
      ../..
make -j 4
make install
popd
```

windows:
```
mkdir "cmake\build"
pushd "cmake\build"
cmake -DgRPC_INSTALL=ON -DgRPC_BUILD_TESTS=OFF -DCMAKE_CXX_STANDARD=17 -DCMAKE_INSTALL_PREFIX=%MY_INSTALL_DIR% ..\..
cmake --build . --config Release --target install -j 4
popd
```

3. build grpc from source
[building grpc](https://github.com/grpc/grpc/blob/master/BUILDING.md#build-from-source)
[how to start using](https://github.com/grpc/grpc/tree/master/src/cpp#to-start-using-grpc-c)

4. build the project
mac/linux:
```bash
mkdir -p cmake/build
pushd cmake/build
cmake -DCMAKE_PREFIX_PATH=$MY_INSTALL_DIR ../..
make -j 4
```

windows:
```bash
mkdir "cmake\build"
pushd "cmake\build"
cmake -DCMAKE_INSTALL_PREFIX=%MY_INSTALL_DIR% ..\..
cmake --build . --config Release -j 4
popd
```

5. run 
```bash
./greeter_server
```
