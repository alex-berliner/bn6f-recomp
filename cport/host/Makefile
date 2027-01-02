# Host build of the lifted C + hand-written replacements, for differential
# testing (`make -C cport/host test`). Guest RAM is mapped at its real
# addresses, so memory accesses are plain pointer accesses as on the GBA.
# -m32: the guest pointers in bn6f_structs.h are C pointers, 4 bytes as on the GBA (needs gcc-multilib).
CC      := $(shell command -v ccache >/dev/null && echo "ccache gcc -m32" || echo "gcc -m32")
BUILD   := ../build-host
CFLAGS  := -O1 -g0 -DTARGET_FLAT -DDIFFTEST -I../include -I. -fno-strict-aliasing \
           -Wno-unused-label -Wno-unused-variable -Wno-unused-but-set-variable -w -Werror=implicit-function-declaration
# Every load and store of the game's code calls a hook (difftest.c, "Silent stores"): the kernel form of the address sanitizer, without
# its shadow memory.
HOOKS   := -fsanitize=kernel-address -fasan-shadow-offset=0 --param asan-instrumentation-with-call-threshold=0 \
           --param asan-stack=0 --param asan-globals=0
LIFTED  := $(wildcard ../src/lifted/*.c)
SRCS    := $(LIFTED) $(sort $(shell find ../src/game -name "*.c")) ../src/runtime/cpu.c ../src/runtime/swi.c \
           ../src/runtime/reloc.c memmap.c difftest.c difftest_gen.c
OBJS    := $(patsubst ../%.c,$(BUILD)/%.o,$(filter ../%,$(SRCS))) $(BUILD)/host/memmap.o $(BUILD)/host/difftest.o $(BUILD)/host/difftest_gen.o
# Each object's real header dependencies ($(BUILD)/**/*.d), so a changed header
# rebuilds only the files that include it.
DEPFLAGS := -MMD -MP

all: $(BUILD)/difftest

$(BUILD)/%.o: ../%.c Makefile
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(HOOKS) $(DEPFLAGS) -c $< -o $@

$(BUILD)/host/%.o: %.c Makefile
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(DEPFLAGS) -c $< -o $@

-include $(OBJS:.o=.d)

$(BUILD)/difftest: $(OBJS)
	$(CC) -rdynamic -o $@ $(OBJS) -lpthread -ldl

test: $(BUILD)/difftest
	cd .. && BN6F_ROM=../bn6f/bn6f.gba $(BUILD:../%=%)/difftest -n $(or $(N),300)

.PHONY: all test
