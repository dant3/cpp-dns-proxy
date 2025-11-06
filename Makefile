.PHONY: clean install setup build test

clean:
	rm -Rf build

install:
	conan install . --build=missing -s build_type=Debug

setup: install
	cmake -S . -B build/Debug -DCMAKE_MAKE_PROGRAM=ninja -G Ninja -DCMAKE_TOOLCHAIN_FILE=build/Debug/generators/conan_toolchain.cmake -DCMAKE_BUILD_TYPE=Debug

build: setup
	cmake --build build/Debug

test: build
	ctest --test-dir build/Debug

