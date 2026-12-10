BUILD_DIR = builds
SRC_DIR = src
SRC_FILES = $(wildcard $(SRC_DIR)/*.c)
OBJ_NAME = simulator
INCLUDE_PATHS = -Iinclude
COMPILER_FLAGS = -Wall -Wextra -Wall -std=c99 -fopenmp -march=native
OPT_LEVEL = -O3 # Need to be careful on this for accuracy sakes
THREADS = 12

gcc:
	gcc-15 $(COMPILER_FLAGS) $(INCLUDE_PATHS) $(SRC_FILES) -o $(BUILD_DIR)/$(OBJ_NAME) $(OPT_LEVEL)

r:
	OMP_NUM_THREADS=$(THREADS) ./$(BUILD_DIR)/$(OBJ_NAME)

log:
	@sudo ./../../../3RD_YEAR/dissertation/programPerformanceAnalysisTool/builds/processor $(OBJ_NAME)

c:
	rm $(BUILD_DIR)/$(OBJ_NAME)

debug:
	lldb builds/$(OBJ_NAME)

loc:
	git ls-files '*.c' '*.h' | xargs wc -l
