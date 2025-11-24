CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -g
LIBS = -lboost_program_options -lcryptopp

TARGET = client
SOURCES = main.cpp UserInterface.cpp ConnectionManager.cpp Authenticator.cpp FileHandler.cpp
HEADERS = UserInterface.h ConnectionManager.h Authenticator.h FileHandler.h
OBJS = $(SOURCES:.cpp=.o)

# Основная цель
$(TARGET): $(OBJS)
	$(CXX) $(OBJS) -o $(TARGET) $(LIBS)

# Компиляция объектных файлов
%.o: %.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Очистка
clean:
	rm -f $(OBJS) $(TARGET)

# Перекомпиляция
rebuild: clean $(TARGET)

# Установка (если нужно)
install: $(TARGET)
	cp $(TARGET) /usr/local/bin/

# Отладочная сборка
debug: CXXFLAGS += -DDEBUG -g3 -O0
debug: rebuild

# Зависимости
main.o: main.cpp UserInterface.h ConnectionManager.h Authenticator.h FileHandler.h
UserInterface.o: UserInterface.cpp UserInterface.h
ConnectionManager.o: ConnectionManager.cpp ConnectionManager.h
Authenticator.o: Authenticator.cpp Authenticator.h
FileHandler.o: FileHandler.cpp FileHandler.h

# Дополнительные цели
.PHONY: clean rebuild install debug
