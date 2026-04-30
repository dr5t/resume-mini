CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra

TARGET = ResumeBuilder
SRCS = main.cpp Resume.cpp ResumeManager.cpp
OBJS = $(SRCS:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)
