CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -g
LIBS = 

# Целевой файл и исходники
TARGET = client
SOURCES = main.cpp UserInterface.cpp ConnectionManager.cpp Authenticator.cpp FileHandler.cpp
HEADERS = UserInterface.h ConnectionManager.h Authenticator.h FileHandler.h
OBJS = $(SOURCES:.cpp=.o)

# Основная цель - сборка клиента
$(TARGET): $(OBJS)
	$(CXX) $(OBJS) -o $(TARGET) $(LIBS)

# Компиляция объектных файлов
%.o: %.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Очистка собранных файлов
clean:
	rm -f $(OBJS) $(TARGET)

# Пересборка проекта
rebuild: clean $(TARGET)

# Отладочная сборка
debug: CXXFLAGS += -DDEBUG -g3 -O0
debug: rebuild

# Зависимости файлов
main.o: main.cpp UserInterface.h ConnectionManager.h Authenticator.h FileHandler.h
UserInterface.o: UserInterface.cpp UserInterface.h
ConnectionManager.o: ConnectionManager.cpp ConnectionManager.h
Authenticator.o: Authenticator.cpp Authenticator.h
FileHandler.o: FileHandler.cpp FileHandler.h

# Файлы для очистки
.PHONY: clean rebuild install debug
