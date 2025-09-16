SRC_DIR = src
EXE_DIR = bin

CC = g++
CFLAGS = -Wall -std=c++23 -O2

CXX_SRC_FILES = $(wildcard $(SRC_DIR)/*.cpp)
PY_SRC_FILES = $(wildcard $(SRC_DIR)/*.py)
SRC_FILES = $(CXX_SRC_FILES) $(PY_SRC_FILES)
TARGET = tester

.PHONY: all clean run

all: $(EXE_DIR)/$(TARGET)

$(EXE_DIR)/$(TARGET): $(SRC_FILES)
	mkdir -p $(EXE_DIR)
	cp $(PY_SRC_FILES) $(EXE_DIR)
	$(CC) $(CFLAGS) -o $(EXE_DIR)/$(TARGET) $(CXX_SRC_FILES)

clean:
	rm -rf $(EXE_DIR)

run: $(EXE_DIR)/$(TARGET)
	@echo "Running $(TARGET) with parameters: $(filter-out $@,$(MAKECMDGOALS))"
	@cd $(EXE_DIR) && ./$(TARGET) $(filter-out $@,$(MAKECMDGOALS))

.DEFAULT:
	@: