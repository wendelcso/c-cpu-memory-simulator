.PHONY: all bcpu bmem bdisk bmem-debug run run-cpu run-disk clean

all: bcpu bmem bdisk

bcpu:
	@mkdir -p bin
	@gcc -Wall -Iinclude/cpu_basic src/cpu_basic/main.c src/cpu_basic/sistema.c src/cpu_basic/programas.c -o ./bin/cpu_basic

bmem:
	@mkdir -p bin
	@gcc -Wall -Iinclude/memory_hierarchy src/memory_hierarchy/main.c src/memory_hierarchy/cpu.c src/memory_hierarchy/memoria.c src/memory_hierarchy/hd.c -o ./bin/memory_sim

bdisk:
	@mkdir -p bin
	@gcc -Wall src/tools/disk_generator.c -o ./bin/disk_gen

bmem-debug:
	@mkdir -p bin
	@gcc -g -Wall -Iinclude/memory_hierarchy src/memory_hierarchy/main.c src/memory_hierarchy/cpu.c src/memory_hierarchy/memoria.c src/memory_hierarchy/hd.c -o ./bin/memory_sim_debug

run:
	@if [ -x ./bin/memory_sim ]; then ./bin/memory_sim; else echo "Error: ./bin/memory_sim not found. Run 'make' first."; exit 1; fi

run-cpu:
	@if [ -x ./bin/cpu_basic ]; then ./bin/cpu_basic; else echo "Error: ./bin/cpu_basic not found. Run 'make' first."; exit 1; fi

run-disk:
	@if [ -x ./bin/disk_gen ]; then ./bin/disk_gen; else echo "Error: ./bin/disk_gen not found. Run 'make' first."; exit 1; fi

clean:
	@rm -rf ./bin/*
