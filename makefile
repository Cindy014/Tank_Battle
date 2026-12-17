

CXX ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -O2 -Iheads
LDFLAGS ?=
LDLIBS ?= -lncurses

TARGET := main

SOURCES := $(wildcard *.C) \
           $(wildcard objects/*.C) \
           $(wildcard collision/*.C) \
           $(wildcard maps/*.C)

OBJECTS := $(SOURCES:.C=.o)
DEPS := $(OBJECTS:.o=.d)

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(LDFLAGS) -o $@ $^ $(LDLIBS)

%.o: %.C
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -MMD -MP -c $< -o $@

clean:
	rm -f $(TARGET) $(OBJECTS) $(DEPS)

-include $(DEPS)


