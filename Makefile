CC      = gcc
CXX     = g++
CFLAGS  = -Wall -Wextra -std=c11   -Iinclude
CXXFLAGS= -Wall -Wextra -std=c++17 -Iinclude

TARGET  = inventory_manager
OBJS    = src/inventory.o src/InventoryManager.o src/main.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

src/inventory.o: src/inventory.c include/inventory.h
	$(CC) $(CFLAGS) -c $< -o $@

src/InventoryManager.o: src/InventoryManager.cpp include/InventoryManager.h include/inventory.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

src/main.o: src/main.cpp include/InventoryManager.h include/inventory.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f src/*.o $(TARGET) inventory.dat

.PHONY: all clean
