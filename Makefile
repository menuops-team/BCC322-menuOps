CMAKE ?= cmake
BUILD_DIR ?= build-qt

# Framework sources contain no Qt dependencies.
SRC = $(wildcard src/domain/*.cpp src/application/*.cpp)
TEST_SRC = $(SRC)

UNIT_SRC = $(wildcard test/unit/*.cpp)
FUNC_SRC = $(wildcard test/func/*.cpp)

build:
	$(CMAKE) -S . -B $(BUILD_DIR) -DMENUOPS_BUILD_DESKTOP=ON
	$(CMAKE) --build $(BUILD_DIR)

run: build
	./$(BUILD_DIR)/menuops

build_unit:
	g++ $(UNIT_SRC) $(TEST_SRC) -Wall -std=c++17 -Iinclude -Isrc -o bin/unit_testes

run_unit: build_unit
	./bin/unit_testes

build_func:
	g++ $(FUNC_SRC) $(TEST_SRC) -Wall -std=c++17 -Iinclude -Isrc -o bin/func_testes

run_func: build_func
	./bin/func_testes

run_db:
	$(CMAKE) -S . -B build-core -DMENUOPS_BUILD_DESKTOP=OFF -DBUILD_TESTING=ON
	$(CMAKE) --build build-core --target test_sqlite_inventory
	cd build-core && ctest --output-on-failure

build_o:
	mkdir -p bin
	g++ -Wall -std=c++17 -Iinclude -Isrc -c $(SRC)
	mv *.o bin/

build_a: build_o
	ar rcs bin/app.a bin/*.o

build_so: build_o
	g++ -shared bin/*.o -o bin/app.so

build_dll: build_o
	g++ -shared bin/*.o -o bin/app.dll

build_dll_app: build_dll build

.PHONY: docs build run build_unit run_unit build_func run_func run_db build_dll_app build_o build_a build_so build_dll clean
docs:
	doxygen Doxyfile

clean:
	rm -f bin/*.o bin/*.a bin/*.so bin/*.dll bin/*.exe bin/app bin/unit_testes bin/func_testes *.o
	rm -rf $(BUILD_DIR) build-core
