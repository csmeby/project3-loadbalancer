CXX = g++
CXXFLAGS = -std=c++11 -Wall -O2
TARGET = load_balancer

SRCS = main.cpp Config.cpp WebServer.cpp LoadBalancer.cpp Switch.cpp Logger.cpp
OBJS = $(SRCS:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET) simulation.log

# Doxygen documentation
doc:
	doxygen Doxyfile

.PHONY: all clean doc
