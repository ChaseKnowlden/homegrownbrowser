# Makefile for HomegrownBrowser with Qt6
CXX = g++
MOC = moc
CXXFLAGS = -std=c++17 -Wall -Wextra -I. -Ibrowser -fPIC
QT6_CFLAGS = $(shell pkg-config --cflags Qt6Widgets Qt6Network)
QT6_LIBS = $(shell pkg-config --libs Qt6Widgets Qt6Network)

# Source files
SRCS = main.cpp \
       browser/browser_window.cpp \
       browser/rendering_engine.cpp \
       browser/network_manager.cpp

# MOC files (Qt meta-object compiler)
MOC_HEADERS = browser/browser_window.h
MOC_SRCS = $(MOC_HEADERS:.h=_moc.cpp)

# Object files
OBJS = $(SRCS:.cpp=.o) $(MOC_SRCS:.cpp=.o)

# Executable name
TARGET = homegrownbrowser

# Default target
all: $(TARGET)

# Link the executable
$(TARGET): $(OBJS)
	$(CXX) $(OBJS) -o $(TARGET) $(QT6_LIBS)

# Compile source files
%.o: %.cpp
	$(CXX) $(CXXFLAGS) $(QT6_CFLAGS) -c $< -o $@

# Generate MOC files
%_moc.cpp: %.h
	$(MOC) $< -o $@

# Clean build files
clean:
	rm -f $(OBJS) $(MOC_SRCS) $(TARGET)
	rm -f browser/*_moc.cpp browser/*.o

# Run the browser
run: $(TARGET)
	./$(TARGET)

.PHONY: all clean run
