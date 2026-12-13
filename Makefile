CXX ?= c++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra

TARGET := build/perlin
SOURCES := main.cpp
HEADERS := include/Perlin.h

.PHONY: run clean

run: $(TARGET)
	./$(TARGET)

$(TARGET): $(SOURCES) $(HEADERS)
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $@

clean:
	rm -f $(TARGET)
