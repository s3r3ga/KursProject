# Компилятор и флаги
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -g
LIBS = -lssl -lcrypto

# Целевой файл и исходники
TARGET = client
SOURCES = main.cpp UserInterface.cpp ConnectionManager.cpp Authenticator.cpp FileHandler.cpp
HEADERS = UserInterface.h ConnectionManager.h Authenticator.h FileHandler.h
OBJS = $(SOURCES:.cpp=.o)

$(TARGET): $(OBJS)
	$(CXX) $(OBJS) -o $(TARGET) $(LIBS)

%.o: %.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

rebuild: clean $(TARGET)

.PHONY: clean rebuild
