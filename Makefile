CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17 -MMD -MP

SRCS = main.cpp Conta.cpp ContaCorrente.cpp ContaPoupanca.cpp
OBJS = $(SRCS:.cpp=.o)
DEPS = $(OBJS:.o=.d)

ifeq ($(OS),Windows_NT)
    TARGET = caixa_eletronico.exe
    RM = del /Q
else
    TARGET = caixa_eletronico
    RM = rm -f
endif

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: all
	./$(TARGET)

clean:
	$(RM) $(OBJS) $(DEPS) $(TARGET)

.PHONY: all run clean

-include $(DEPS)
