CC 			= gcc 
CFLAGS 		= -Wall -Wextra -O0 -g -lpthread 
PROGS 		= philosophes producer_consumer reader_writer
COMPARE		= compare_lock

PART1 		= $(addprefix build/part1/, $(PROGS))
PART2 		= $(addprefix build/part2/, $(COMPARE))
PART2_TAS	= $(addprefix build/part2/tas/, $(addsuffix _tas, $(PROGS)))
PART2_TATAS	= $(addprefix build/part2/tatas/, $(addsuffix _tatas, $(PROGS)))

.PHONY: all clean test 

all: $(PART1) $(PART2) $(PART2_TAS) $(PART2_TATAS)

build/part1/%: src/part1/%.c
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -o $@ $<

build/part2/% : src/part2/%.c 
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -I./src/part2/tas -I./src/part2/tatas -o $@ $<

build/part2/tas/%: src/part2/tas/%.c
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -I./src/part2/tas -o $@ $<

build/part2/tatas/%: src/part2/tatas/%.c
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -I./src/part2/tatas -o $@ $<

result:
	mkdir -p "results"

test: all 
	./src/part1/benchmark_part1.sh
	./src/part2/tas/benchmark_tas.sh
	./src/part2/tatas/benchmark_tatas.sh
	./src/part2/benchmark_compare_lock.sh

clean:
	rm -rf build results
