CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -g -I..
LIBS = -lssl -lcrypto -lUnitTest++

TEST_TARGET = test_client
TEST_SOURCE = test_all.cpp
TEST_OBJ = $(TEST_SOURCE:.cpp=.o)

# Файлы исходного кода из родительской директории
SRC_FILES = ../UserInterface.cpp \
            ../ConnectionManager.cpp \
            ../Authenticator.cpp \
            ../FileHandler.cpp
SRC_OBJS = $(SRC_FILES:.cpp=.o)

# Правило по умолчанию для тестов
all: $(TEST_TARGET)

# Сборка тестового клиента
$(TEST_TARGET): $(TEST_OBJ) $(SRC_OBJS)
	$(CXX) $(TEST_OBJ) $(SRC_OBJS) -o $(TEST_TARGET) $(LIBS)

# Компиляция тестового файла
$(TEST_OBJ): $(TEST_SOURCE)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Компиляция исходных файлов для тестов
../%.o: ../%.cpp ../%.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Запуск тестов
test: $(TEST_TARGET)
	@echo "=========================================="
	@echo "   ЗАПУСК ВСЕХ МОДУЛЬНЫХ ТЕСТОВ"
	@echo "=========================================="
	./$(TEST_TARGET)

# Очистка тестов
clean:
	rm -f $(TEST_OBJ) $(TEST_TARGET) ../*.o
	rm -f test_*.txt test_*.bin test_*.out 2>/dev/null || true
	rm -f temp_*.txt temp_*.bin 2>/dev/null || true

.PHONY: all test clean
