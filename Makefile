CC 			= gcc 
CFLAGS 		= -Wall -Wextra -O0 -g -lpthread 
PROGS 		= philosophes producer_consumer
COMPARE		= compare_lock

PART1 		= $(addprefix build/part1/, $(PROGS))
PART2 		= $(addprefix build/part2/, $(COMPARE))
PART2_TAS	= $(addprefix build/part2/tas/, $(addsuffix _tas, $(PROGS)))
PART2_TATAS	= $(addprefix build/part2/tatas/, $(addsuffix _tatas, $(PROGS)))

.PHONY: all clean 

all: $(PART1) $(PART2_TAS) 

build/part1/%: src/part1/%.c
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -o $@ $<

build/part2/% : src/part2/%.c 
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -o $@ $<

build/part2/tas/%: src/part2/tas/%.c
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -o $@ $<

build/part2/tatas/%: src/part2/tatas/%.c
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -o $@ $<

clean:
	rm -rf build results
