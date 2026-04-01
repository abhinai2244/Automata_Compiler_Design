CXX = g++
CXXFLAGS = -std=c++11 -O2
TARGET = compiler_demo
SRCS = main.cpp 1_lexical.cpp 2_syntax.cpp 3_semantic.cpp 4_icg.cpp 5_opt.cpp 6_codegen.cpp
OBJS = $(SRCS:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

%.o: %.cpp global.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)
