CXX = g++
CXXFLAGS = -Wall -std=c++11 -D_UNICODE
TARGET = cipher_app
TEST_TARGET = cipher_test
SRCS = main.cpp modAlphaCipher.cpp
TEST_SRCS = test.cpp modAlphaCipher.cpp

# Основная программа
$(TARGET): $(SRCS) wide_utils.h
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRCS)

# Тесты
$(TEST_TARGET): $(TEST_SRCS) wide_utils.h
	$(CXX) $(CXXFLAGS) -o $(TEST_TARGET) $(TEST_SRCS) -lUnitTest++

# Запуск программы
run: $(TARGET)
	./$(TARGET)

# Запуск тестов
test: $(TEST_TARGET)
	./$(TEST_TARGET)

# Очистка
clean:
	rm -f $(TARGET) $(TEST_TARGET)

.PHONY: clean run test