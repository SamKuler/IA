SRC_DIR = src
EXE_DIR = bin

CC = g++
GDB = gdb

CXX_STANDARD = c++17

CFLAGS = -Wall -std=$(CXX_STANDARD) -O2
DEBUG_FLAGS = -Wall -std=$(CXX_STANDARD) -g -Og

CXX_SRC_FILES = $(wildcard $(SRC_DIR)/*.cpp)
PY_SRC_FILES = $(wildcard $(SRC_DIR)/*.py)
SRC_FILES = $(CXX_SRC_FILES) $(PY_SRC_FILES)
TARGET = tester

.PHONY: all clean run

all: $(EXE_DIR)/$(TARGET)

$(EXE_DIR)/$(TARGET): $(SRC_FILES)
	mkdir -p $(EXE_DIR)
	@if [ -n "$(PY_SRC_FILES)" ] ; then \
		echo "Copying Python files"; \
		cp $(PY_SRC_FILES) $(EXE_DIR); \
	else \
		echo "No Python files found"; \
	fi
	@if [ -n "$(CXX_SRC_FILES)" ] ; then \
		echo "Compiling C++ files"; \
		$(CC) $(CFLAGS) -o $(EXE_DIR)/$(TARGET) $(CXX_SRC_FILES); \
	else \
		echo "No C++ files found"; \
	fi
	@echo "Build complete. Executable is located in $(EXE_DIR)/$(TARGET)"

clean:
	rm -rf $(EXE_DIR)

run: $(EXE_DIR)/$(TARGET)
	@if [ -n "$(filter-out $@,$(MAKECMDGOALS))" ] ; then \
		echo "Running $(TARGET) with parameters: $(filter-out $@,$(MAKECMDGOALS))"; \
	else \
		echo "Running $(TARGET) without parameters"; \
	fi
	@cd $(EXE_DIR) && ./$(TARGET) $(filter-out $@,$(MAKECMDGOALS))


debug:
	$(CC) $(DEBUG_FLAGS) -g -o $(EXE_DIR)/$(TARGET) $(CXX_SRC_FILES)
	$(GDB) $(EXE_DIR)/$(TARGET)

anal: $(PY_SRC_FILES)
	@cp $(PY_SRC_FILES) $(EXE_DIR)
	@echo "Plotting data"
	@cd $(EXE_DIR) && python3 analyzer.py $(filter-out $@,$(MAKECMDGOALS))


.DEFAULT:
	@: