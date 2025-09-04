EXE = translate

SRCS = main.c address.c memory.c tlb.c
OBJS = $(SRCS:.c=.o)

$(EXE): $(OBJS)
	cc -O3 -Wall -o $(EXE) $(OBJS)

%.o: %.c
	cc -O3 -Wall -c $< -o $@

format:
	clang-format -style=file -i *.c

clean:
	rm -f $(OBJS) $(EXE)

runall:
	@echo "========== Running All Tests =========="
	@echo "Task 1 Tests:"
	@echo "Test 'spec.txt':" ; \
	if ./$(EXE) -f cases/task1/spec.txt -t task1 | diff -q - cases/task1/spec.out > /dev/null; then \
		echo "Passed"; else echo "Failed"; fi
	@echo "Test 'spec-mask.txt':" ; \
	if ./$(EXE) -f cases/task1/spec-mask.txt -t task1 | diff -q - cases/task1/spec-mask.out > /dev/null; then \
		echo "Passed"; else echo "Failed"; fi
	@echo "Test 'bound.txt':" ; \
	if ./$(EXE) -f cases/task1/bound.txt -t task1 | diff -q - cases/task1/bound.out > /dev/null; then \
		echo "Passed"; else echo "Failed"; fi
	@echo ""
	@echo "Task 2 Tests:"
	@echo "Test 'spec.txt':" ; \
	if ./$(EXE) -f cases/task1/spec.txt -t task2 | diff -q - cases/task2/spec.out > /dev/null; then \
		echo "Passed"; else echo "Failed"; fi
	@echo "Test 'spec-mask.txt':" ; \
	if ./$(EXE) -f cases/task1/spec-mask.txt -t task2 | diff -q - cases/task2/spec-mask.out > /dev/null; then \
		echo "Passed"; else echo "Failed"; fi
	@echo "Test 'bound.txt':" ; \
	if ./$(EXE) -f cases/task1/bound.txt -t task2 | diff -q - cases/task2/bound.out > /dev/null; then \
		echo "Passed"; else echo "Failed"; fi
	@echo "Test 'same.txt':" ; \
	if ./$(EXE) -f cases/task2/same.txt -t task2 | diff -q - cases/task2/same.out > /dev/null; then \
		echo "Passed"; else echo "Failed"; fi
	@echo "Test '3page.txt':" ; \
	if ./$(EXE) -f cases/task2/3page.txt -t task2 | diff -q - cases/task2/3page.out > /dev/null; then \
		echo "Passed"; else echo "Failed"; fi
	@echo "Test '255.txt':" ; \
	if ./$(EXE) -f cases/task2/255.txt -t task2 | diff -q - cases/task2/255.out > /dev/null; then \
		echo "Passed"; else echo "Failed"; fi
	@echo "Test '255-more.txt':" ; \
	if ./$(EXE) -f cases/task2/255-more.txt -t task2 | diff -q - cases/task2/255-more.out > /dev/null; then \
		echo "Passed"; else echo "Failed"; fi
	@echo ""
	@echo "Task 3 Tests:"
	@echo "Test 'spec2.txt':" ; \
	if ./$(EXE) -f cases/task3/spec2.txt -t task3 | diff -q - cases/task3/spec2.out > /dev/null; then \
		echo "Passed"; else echo "Failed"; fi
	@echo "Test '512.txt':" ; \
	if ./$(EXE) -f cases/task3/512.txt -t task3 | diff -q - cases/task3/512.out > /dev/null; then \
		echo "Passed"; else echo "Failed"; fi
	@echo "Test 'loop.txt':" ; \
	if ./$(EXE) -f cases/task3/loop.txt -t task3 | diff -q - cases/task3/loop.out > /dev/null; then \
		echo "Passed"; else echo "Failed"; fi
	@echo ""
	@echo "Task 4 Tests:"
	@echo "Test 'basic.txt':" ; \
	if ./$(EXE) -f cases/task4/basic.txt -t task4 | diff -q - cases/task4/basic.out > /dev/null; then \
		echo "Passed"; else echo "Failed"; fi
	@echo "Test '3page.txt':" ; \
	if ./$(EXE) -f cases/task2/3page.txt -t task4 | diff -q - cases/task4/3page.out > /dev/null; then \
		echo "Passed"; else echo "Failed"; fi
	@echo "Test 'lru.txt':" ; \
	if ./$(EXE) -f cases/task4/lru.txt -t task4 | diff -q - cases/task4/lru.out > /dev/null; then \
		echo "Passed"; else echo "Failed"; fi
	@echo "Test 'spec2.txt':" ; \
	if ./$(EXE) -f cases/task3/spec2.txt -t task4 | diff -q - cases/task4/spec2.out > /dev/null; then \
		echo "Passed"; else echo "Failed"; fi
	@echo "========== All Tests Completed =========="