.PHONY: all debug release flash test clean

HOST_CXX ?= c++
HOST_TEST_DIR := build/host-tests

all: debug

debug:
	cmake --preset debug
	cmake --build --preset debug

release:
	cmake --preset release
	cmake --build --preset release

flash: debug
	./flash.sh --no-build

test:
	mkdir -p $(HOST_TEST_DIR)
	$(HOST_CXX) -std=c++20 -Wall -Wextra -Wpedantic -Isrc -Iinclude \
		tests/interface_command_parser_test.cpp \
		src/app/interface_command_parser.cpp \
		-o $(HOST_TEST_DIR)/interface_command_parser_test
	$(HOST_TEST_DIR)/interface_command_parser_test
	$(HOST_CXX) -std=c++20 -Wall -Wextra -Wpedantic -Isrc -Iinclude \
		tests/pid_controller_test.cpp src/app/pid_controller.cpp \
		-o $(HOST_TEST_DIR)/pid_controller_test
	$(HOST_TEST_DIR)/pid_controller_test
	$(HOST_CXX) -std=c++20 -Wall -Wextra -Wpedantic -Isrc -Iinclude \
		tests/speed_control_state_machine_test.cpp \
		src/app/speed_control_state_machine.cpp \
		-o $(HOST_TEST_DIR)/speed_control_state_machine_test
	$(HOST_TEST_DIR)/speed_control_state_machine_test

clean:
	cmake -E remove_directory build
	cmake -E remove_directory build-release
