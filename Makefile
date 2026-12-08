# ======================
# Basic setup
# ======================

# Default to the debug build for tools that need compile_commands.json.
# Override per invocation: `make format BUILD_DIR=build/release`
BUILD_DIR ?= build/debug
SRC_DIR   ?= .
JOBS      := $(shell nproc 2>/dev/null || getconf _NPROCESSORS_ONLN 2>/dev/null || echo 1)

RUN_NAME ?= ${shell sed -n 's/^[[:space:]]*project([[:space:]]*\([A-Za-z0-9_]*\).*/\1/p' CMakeLists.txt | head -n1}

.PHONY: debug release relwithdebinfo debug-static release-static release-native \
        clean format fix fixChanges test run perf

# ======================
# Platform detection
# ======================

RUN_CMD := kitty -e bash -c "cd bin && ./$(RUN_NAME); exec zsh"

ifeq ($(OS),Windows_NT)
	RUN_CMD = start cmd /k "cd bin && $(RUN_NAME).exe"
endif

# ======================
# Build (via CMake presets)
# ======================

debug:
	cmake --workflow --preset debug

release:
	cmake --workflow --preset release

relwithdebinfo:
	cmake --workflow --preset relwithdebinfo

debug-static:
	cmake --workflow --preset debug-static

release-static:
	cmake --workflow --preset release-static

release-native:
	cmake --workflow --preset release-native

# ======================
# Clean (CMake-safe)
# ======================

clean:
	cmake --build $(BUILD_DIR) --target clean

# ======================
# Formatting / Tidy
# ======================

format:
	find $(CURDIR)/src -type f \( -name "*.cpp" -o -name "*.hpp" \) \
		| xargs -P$(JOBS) clang-format --dry-run --Werror
	run-clang-tidy -quiet -j$(JOBS) -p $(BUILD_DIR) $(CURDIR)/src

fix:
	run-clang-tidy -quiet -fix -j$(JOBS) -p $(BUILD_DIR) $(CURDIR)/src
	find $(CURDIR)/src -type f \( -name "*.cpp" -o -name "*.hpp" \) \
		| xargs -P$(JOBS) clang-format -i --Werror

fixChanges:
	git diff --cached --name-only --diff-filter=d \
		| grep -E '\.(cpp|hpp)$$' \
		| xargs -r run-clang-tidy -quiet -fix -j$(JOBS) -p $(BUILD_DIR)

	git diff --name-only --diff-filter=d \
		| grep -E '\.(cpp|hpp)$$' \
		| xargs -r run-clang-tidy -quiet -fix -j$(JOBS) -p $(BUILD_DIR)

	git diff --cached --name-only --diff-filter=d \
		| grep -E '\.(cpp|hpp)$$' \
		| xargs -r -P$(JOBS) clang-format -i --Werror

	git diff --name-only --diff-filter=d \
		| grep -E '\.(cpp|hpp)$$' \
		| xargs -r -P$(JOBS) clang-format -i --Werror

# ======================
# Run
# ======================

run:
	$(RUN_CMD)

# ======================
# Tests
# ======================

test:
	cmake --build $(BUILD_DIR) -j $(JOBS)
	ctest --test-dir $(BUILD_DIR) --output-on-failure

# ======================
# Profiling
# ======================

ifneq ($(OS),Windows_NT)

FLAMEGRAPH_DIR   ?= $(HOME)/Flamegraph
PERF_BROWSER     ?= firefox
PERF_SKIP_SYSCTL ?= 0

perf:
	@test -x "$(FLAMEGRAPH_DIR)/flamegraph.pl" || \
		{ echo "FlameGraph not found at $(FLAMEGRAPH_DIR)"; echo "Set FLAMEGRAPH_DIR=..."; exit 1; }
	kitty -e bash -c "cd bin && \
	if [ \"$(PERF_SKIP_SYSCTL)\" = \"0\" ]; then sudo sysctl -w kernel.perf_event_paranoid=1 && sudo sysctl -w kernel.kptr_restrict=0; fi && \
	perf record -F99 -g ./$(RUN_NAME) && \
	perf script | $(FLAMEGRAPH_DIR)/stackcollapse-perf.pl > out.folded && \
	$(FLAMEGRAPH_DIR)/flamegraph.pl out.folded > flamegraph.svg && \
	rm -f out.folded perf.data && $(PERF_BROWSER) flamegraph.svg && exit; exec zsh"

endif