# Compile and run every problem directory that contains main.c.
# One problem: make run PROBLEM=00001_two_sum

CC ?= cc
CFLAGS := -std=c11 -Wall -Wextra -Werror -O1 -g -fsanitize=undefined
CPPFLAGS := -Iinclude -include leetcode.h
LDLIBS := -lm

BUILD := build
PROBLEMS := $(patsubst %/main.c,%,$(sort $(wildcard */main.c)))

.PHONY: test run clean

test:
	@mkdir -p $(BUILD)
	@fail=0; \
	for problem in $(PROBLEMS); do \
		printf '== %s ==\n' "$$problem"; \
		if $(CC) $(CPPFLAGS) $(CFLAGS) -o $(BUILD)/$$problem \
			$$problem/solution.c $$problem/main.c $(LDLIBS) \
			&& ./$(BUILD)/$$problem; then \
			printf 'ok %s\n' "$$problem"; \
		else \
			fail=1; \
		fi; \
	done; \
	exit $$fail

run:
	@if [ -z "$(PROBLEM)" ]; then echo "usage: make run PROBLEM=00001_two_sum"; exit 1; fi
	@mkdir -p $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -o $(BUILD)/$(PROBLEM) \
		$(PROBLEM)/solution.c $(PROBLEM)/main.c $(LDLIBS)
	./$(BUILD)/$(PROBLEM)

clean:
	rm -rf $(BUILD)
