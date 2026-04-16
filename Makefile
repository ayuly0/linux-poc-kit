# PoC Kit Builder

ARCH ?= x64
CONFIG ?= Debug
NAME ?= poc

BUILD_DIR = build/$(ARCH)-$(CONFIG)

.PHONY: all build clean run

all: build

build:
	@mkdir -p $(BUILD_DIR)
	@cd $(BUILD_DIR) && cmake ../../ -DARCH=$(ARCH) -DCMAKE_BUILD_TYPE=$(CONFIG) -DPOC_NAME=$(NAME) -G Ninja -DPROJECT_TYPE=$(PROJECT_TYPE)
	@cmake --build $(BUILD_DIR)
	@ln -sf $(BUILD_DIR)/compile_commands.json .

# Example Targets
build-all:
	@make ARCH=x64 PROJECT_TYPE=ELF build
	@make ARCH=x64 PROJECT_TYPE=SO build
	@make ARCH=x64 PROJECT_TYPE=LOADER build

clean:
	@rm -rf build bin

run-elf:
	@./bin/$(ARCH)/$(CONFIG)/$(NAME)

run-loader:
	@./bin/$(ARCH)/$(CONFIG)/loader ./bin/$(ARCH)/$(CONFIG)/lib$(NAME).so
