SRC_DIR = src
EXE_DIR = bin

CC = g++
NVCC = nvcc
GDB = gdb

CXX_STANDARD = c++17

CFLAGS = -Wall -std=$(CXX_STANDARD) -O2 -fopenmp -DUSE_CUDA
NVCCFLAGS = -O2 -std=$(CXX_STANDARD)

CXX_SRC_FILES = $(wildcard $(SRC_DIR)/*.cpp)
CU_SRC_FILES  = $(wildcard $(SRC_DIR)/*.cu)
PY_SRC_FILES  = $(wildcard $(SRC_DIR)/*.py)

CXX_OBJ_FILES = $(patsubst $(SRC_DIR)/%.cpp, $(EXE_DIR)/%.o, $(CXX_SRC_FILES))
CU_OBJ_FILES  = $(patsubst $(SRC_DIR)/%.cu,  $(EXE_DIR)/%.o, $(CU_SRC_FILES))

TARGET = tester

LDFLAGS = -fopenmp -L/usr/local/cuda/lib64 -lcudart

.PHONY: all clean run debug anal

all: $(EXE_DIR)/$(TARGET)

$(EXE_DIR):
	mkdir -p $(EXE_DIR)

$(EXE_DIR)/%.o: $(SRC_DIR)/%.cpp | $(EXE_DIR)
	$(CC) $(CFLAGS) -I/usr/local/cuda/include -c $< -o $@

$(EXE_DIR)/%.o: $(SRC_DIR)/%.cu | $(EXE_DIR)
	$(NVCC) $(NVCCFLAGS) -c $< -o $@

$(EXE_DIR)/$(TARGET): $(CXX_OBJ_FILES) $(CU_OBJ_FILES)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

copy_py:
	@if [ -n "$(PY_SRC_FILES)" ]; then \
		echo "Copying Python files"; \
		cp $(PY_SRC_FILES) $(EXE_DIR); \
	else \
		echo "No Python files found"; \
	fi

run: all copy_py
	@echo "Running $(TARGET) $(filter-out $@,$(MAKECMDGOALS))"
	@cd $(EXE_DIR) && ./$(TARGET) $(filter-out $@,$(MAKECMDGOALS))

clean:
	rm -rf $(EXE_DIR)

debug: $(CXX_OBJ_FILES) $(CU_OBJ_FILES)
	$(CC) -Wall -std=$(CXX_STANDARD) -g -Og -DUSE_CUDA -fopenmp -o $(EXE_DIR)/$(TARGET) $^ $(LDFLAGS)
	$(GDB) $(EXE_DIR)/$(TARGET)

anal: copy_py
	@echo "Plotting data"
	@cd $(EXE_DIR) && python3 analyzer.py $(filter-out $@,$(MAKECMDGOALS))

.DEFAULT:
	@: