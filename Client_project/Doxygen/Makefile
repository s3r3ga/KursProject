# ============================================================================
# Makefile для сборки клиента векторных вычислений
# ============================================================================

# Компилятор и флаги
CXX = g++                           # Компилятор C++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -g  # Флаги компиляции:
                                         # -std=c++17: Стандарт C++17
                                         # -Wall -Wextra: Все предупреждения
                                         # -O2: Оптимизация скорости
                                         # -g: Отладочная информация
LIBS = -lssl -lcrypto               # Библиотеки: OpenSSL

# Целевые файлы
TARGET = client                     # Имя исполняемого файла
SOURCES = main.cpp UserInterface.cpp ConnectionManager.cpp Authenticator.cpp FileHandler.cpp  # Исходные файлы
OBJS = $(SOURCES:.cpp=.o)           # Объектные файлы

# Основное правило сборки
$(TARGET): $(OBJS)
	$(CXX) $(OBJS) -o $(TARGET) $(LIBS)

# Правило компиляции .cpp файлов в .o файлы
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Очистка сборочных файлов
clean:
	rm -f $(OBJS) $(TARGET)

# PHONY-цели
.PHONY: clean

# ============================================================================
# Дополнительные цели для разработки
# ============================================================================

# Сборка с максимальными предупреждениями
strict: CXXFLAGS += -Werror -pedantic
strict: clean $(TARGET)

# Сборка для отладки
debug: CXXFLAGS += -DDEBUG -O0
debug: clean $(TARGET)

# Сборка для релиза
release: CXXFLAGS += -O3 -DNDEBUG
release: clean $(TARGET)

# Проверка стиля кода
style:
	astyle --style=java --indent=spaces=4 --pad-oper --pad-header \
	       --unpad-paren --add-brackets --convert-tabs \
	       --max-code-length=100 --suffix=none *.cpp *.h

# Генерация документации Doxygen
doxygen:
	doxygen Doxyfile

# Очистка документации
clean-docs:
	rm -rf docs/

# Полная очистка
distclean: clean clean-docs
