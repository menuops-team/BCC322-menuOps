CMAKE ?= cmake
BUILD_DIR ?= build

# Framework sources contain no Qt dependencies.
SRC = $(wildcard src/domain/*.cpp src/application/*.cpp)
TEST_SRC = $(SRC) src/persistence/InMemoryInventoryRepository.cpp

UNIT_SRC = $(wildcard test/unit/*.cpp)
FUNC_SRC = $(wildcard test/func/*.cpp)

build:
	$(CMAKE) -S . -B $(BUILD_DIR) -DMENUOPS_BUILD_DESKTOP=ON
	$(CMAKE) --build $(BUILD_DIR) --target menuops_desktop

run: build
	./$(BUILD_DIR)/menuops

build_unit:
	g++ $(UNIT_SRC) $(TEST_SRC) -Wall -std=c++17 -pthread -Iinclude -Isrc -o bin/unit_testes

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


build_qt_test:
	$(CMAKE) -S . -B $(BUILD_DIR) -DMENUOPS_BUILD_DESKTOP=ON -DBUILD_TESTING=ON
	$(CMAKE) --build $(BUILD_DIR) --target test_qt_gui

run_qt_test: build_qt_test
	ctest --test-dir $(BUILD_DIR) -R qt_gui_interaction --output-on-failure

build_o:
	mkdir -p bin
	g++ -Wall -std=c++17 -Iinclude -Isrc -c $(SRC)
	mv *.o bin/

build_a: build_o
	ar rcs bin/app.a bin/*.o

# Gera LN, DA e GUI (.dll no Windows, .so no Linux) e o executavel, em $(BUILD_DIR)
build_dll: build

build_so: build

build_dll_app: build

.PHONY: docs build run build_unit run_unit build_func run_func run_db build_qt_test run_qt_test build_dll_app build_o build_a build_so build_dll clean
docs:
	@(cat Doxyfile; if command -v dot >/dev/null 2>&1; then \
		printf "\nHAVE_DOT = YES\n"; else printf "\nHAVE_DOT = NO\n"; fi) | doxygen -

clean:
	rm -f bin/*.o bin/*.a bin/*.so bin/*.dll bin/*.exe bin/app bin/unit_testes bin/func_testes *.o
	rm -rf $(BUILD_DIR) build-core
