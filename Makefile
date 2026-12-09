RUN_NAME  ?= Util
JOBS      := $(shell nproc 2>/dev/null || getconf _NPROCESSORS_ONLN 2>/dev/null || echo 1)

.PHONY: debug release relwithdebinfo debug-shared release-shared release-native test clean format tidy fix run

# Configure (or reconfigure) then build.
define meson_build
	@if [ -f $(1)/build.ninja ]; then \
		meson setup --reconfigure $(1) --buildtype=$(2) $(3); \
	else \
		meson setup $(1) --buildtype=$(2) $(3); \
	fi
	meson compile -C $(1) -j $(JOBS)
endef

debug:
	$(call meson_build,build/debug,debug,-Db_sanitize=undefined -Db_lundef=false)

release:
	$(call meson_build,build/release,release,-Db_lto=true)

relwithdebinfo:
	$(call meson_build,build/relwithdebinfo,debugoptimized,-Db_lto=true)

debug-shared:
	$(call meson_build,build/debug-shared,debug,-Ddefault_library=shared -Db_sanitize=undefined -Db_lundef=false)

release-shared:
	$(call meson_build,build/release-shared,release,-Ddefault_library=shared -Db_lto=true)

release-native:
	$(call meson_build,build/release-native,release,-Db_lto=true -Dnative=true)

test:
	$(call meson_build,build/debug,debug -Dbuild_library=true,-Db_sanitize=undefined -Db_lundef=false -Dbuild_tests=true)
	meson test -C build/debug ${RUN_NAME}Tests --verbose
	kitty --directory= -e zsh -c 'meson test -C build/debug ${RUN_NAME}Tests --verbose; echo; read -k 1 -s "?Press any key to exit..."'

clean:
	rm -rf build

format:
	ninja -C build/debug clang-format

tidy:
	ninja -C build/debug clang-tidy

fix:
	ninja -C build/debug clang-tidy
	ninja -C build/debug clang-format

run:
# 	cd bin && ./$(RUN_NAME)
	kitty --directory=bin -e zsh -c './$(RUN_NAME); echo; read -k 1 -s "?Press any key to exit..."'