#include "../UserInterface.h"
#include <UnitTest++/UnitTest++.h>
#include <iostream>
#include <cstring>
#include <sstream>
using namespace std;
struct UserInterfaceFixture {
    UserInterface ui;
    // Вспомогательная функция для проверки параметров
    void checkParams(const ConnectionParams& params, 
                     const string& expectedAddr, 
                     const string& expectedInput, 
                     const string& expectedOutput,
                     const string& expectedUser = "user") {
        CHECK_EQUAL(expectedAddr, params.serverAddress);
        CHECK_EQUAL(expectedInput, params.inputFile);
        CHECK_EQUAL(expectedOutput, params.outputFile);
        CHECK_EQUAL(expectedUser, params.username);
        CHECK_EQUAL(33333, params.serverPort); // значение по умолчанию
    }
};
// ТЕСТИРОВАНИЕ СПРАВКИ (1.1 - 1.4)
SUITE(HelpTests) {
    TEST_FIXTURE(UserInterfaceFixture, Test_1_1_HelpShort) {
        // Тест 1.1: -h
        const char* argv[] = {"test", "-h", nullptr};
        int argc = sizeof(argv)/sizeof(argv[0]) - 1;
        CHECK(!ui.parseCommandLine(argc, const_cast<char**>(argv)));
        CHECK(!ui.getHelp().empty());
    }
    TEST_FIXTURE(UserInterfaceFixture, Test_1_2_HelpLong) {
        // Тест 1.2: --help
        const char* argv[] = {"test", "--help", nullptr};
        int argc = sizeof(argv)/sizeof(argv[0]) - 1;
        CHECK(!ui.parseCommandLine(argc, const_cast<char**>(argv)));
        CHECK(!ui.getHelp().empty());
    }
    TEST_FIXTURE(UserInterfaceFixture, Test_1_3_HelpWithAddress) {
        // Тест 1.3: -h -a 127.0.0.1
        const char* argv[] = {"test", "-h", "-a", "127.0.0.1", nullptr};
        int argc = sizeof(argv)/sizeof(argv[0]) - 1;
        CHECK(!ui.parseCommandLine(argc, const_cast<char**>(argv)));
        CHECK(!ui.getHelp().empty());
    }
    TEST_FIXTURE(UserInterfaceFixture, Test_1_4_AddressWithHelp) {
        // Тест 1.4: -a 127.0.0.1 -h
        const char* argv[] = {"test", "-a", "127.0.0.1", "-h", nullptr};
        int argc = sizeof(argv)/sizeof(argv[0]) - 1;
        CHECK(!ui.parseCommandLine(argc, const_cast<char**>(argv)));
        CHECK(!ui.getHelp().empty());
    }
}
// ТЕСТИРОВАНИЕ РАБОЧИХ ПАРАМЕТРОВ (2.1 - 2.4)
SUITE(WorkingParametersTests) {
    TEST_FIXTURE(UserInterfaceFixture, Test_2_1_BasicParams) {
        // Тест 2.1: -a 127.0.0.1 -i input.txt -o output.bin
        const char* argv[] = {"test", "-a", "127.0.0.1", "-i", "input.txt", "-o", "output.bin", nullptr};
        int argc = sizeof(argv)/sizeof(argv[0]) - 1;
        CHECK(ui.parseCommandLine(argc, const_cast<char**>(argv)));
        checkParams(ui.getParams(), "127.0.0.1", "input.txt", "output.bin", "user");
    }
    TEST_FIXTURE(UserInterfaceFixture, Test_2_2_BasicParamsLong) {
        // Тест 2.2: --address 127.0.0.1 --input input.txt --output output.bin
        const char* argv[] = {"test", "--address", "127.0.0.1", "--input", "input.txt", "--output", "output.bin", nullptr};
        int argc = sizeof(argv)/sizeof(argv[0]) - 1;
        CHECK(ui.parseCommandLine(argc, const_cast<char**>(argv)));
        checkParams(ui.getParams(), "127.0.0.1", "input.txt", "output.bin", "user");
    }
    TEST_FIXTURE(UserInterfaceFixture, Test_2_3_WithUser) {
        // Тест 2.3: -a 127.0.0.1 -i input.txt -o output.bin -u user
        const char* argv[] = {"test", "-a", "127.0.0.1", "-i", "input.txt", "-o", "output.bin", "-u", "user", nullptr};
        int argc = sizeof(argv)/sizeof(argv[0]) - 1;
        CHECK(ui.parseCommandLine(argc, const_cast<char**>(argv)));
        checkParams(ui.getParams(), "127.0.0.1", "input.txt", "output.bin", "user");
    }
    TEST_FIXTURE(UserInterfaceFixture, Test_2_4_DifferentValues) {
        // Тест 2.4: --address 127.0.0.1 --input a.txt --output out.bin --user test
        const char* argv[] = {"test", "--address", "127.0.0.1", "--input", "a.txt", "--output", "out.bin", "--user", "test", nullptr};
        int argc = sizeof(argv)/sizeof(argv[0]) - 1;
        CHECK(ui.parseCommandLine(argc, const_cast<char**>(argv)));
        checkParams(ui.getParams(), "127.0.0.1", "a.txt", "out.bin", "test");
    }
}
// ТЕСТИРОВАНИЕ ИСКЛЮЧЕНИЙ (3.1 - 3.5)
SUITE(ExceptionTests) {
    TEST_FIXTURE(UserInterfaceFixture, Test_3_1_NoParameters) {
        // Тест 3.1: Нет параметров
        const char* argv[] = {"test", nullptr};
        int argc = sizeof(argv)/sizeof(argv[0]) - 1;
        CHECK(ui.parseCommandLine(argc, const_cast<char**>(argv)));
        auto params = ui.getParams();
        CHECK_EQUAL("input.txt", params.inputFile); // значение по умолчанию
        CHECK_EQUAL("output.bin", params.outputFile); // значение по умолчанию
    }
    TEST_FIXTURE(UserInterfaceFixture, Test_3_2_MissingAddressValue) {
        // Тест 3.2: -a (без значения)
        // Должен бросить исключение при попытке разбора
        const char* argv[] = {"test", "-a", nullptr};
        int argc = sizeof(argv)/sizeof(argv[0]) - 1;
        CHECK_THROW(ui.parseCommandLine(argc, const_cast<char**>(argv)), runtime_error);
    }
    TEST_FIXTURE(UserInterfaceFixture, Test_3_3_MissingInputFile) {
        // Тест 3.3: -a 127.0.0.1 
        const char* argv[] = {"test", "-a", "127.0.0.1", nullptr};
        int argc = sizeof(argv)/sizeof(argv[0]) - 1;
        CHECK(ui.parseCommandLine(argc, const_cast<char**>(argv)));
        auto params = ui.getParams();
        CHECK_EQUAL("input.txt", params.inputFile); // значение по умолчанию
    }
    TEST_FIXTURE(UserInterfaceFixture, Test_3_4_UnknownParameter) {
        // Тест 3.4: -a 127.0.0.1 -i input.txt -x
        const char* argv[] = {"test", "-a", "127.0.0.1", "-i", "input.txt", "-x", nullptr};
        int argc = sizeof(argv)/sizeof(argv[0]) - 1;
        CHECK_THROW(ui.parseCommandLine(argc, const_cast<char**>(argv)), runtime_error);
    }
    TEST_FIXTURE(UserInterfaceFixture, Test_3_5_InvalidPort) {
        // Тест 3.5: -a 127.0.0.1 -i input.txt -o output.bin -p 70000
        const char* argv[] = {"test", "-a", "127.0.0.1", "-i", "input.txt", "-o", "output.bin", "-p", "70000", nullptr};
        int argc = sizeof(argv)/sizeof(argv[0]) - 1;
        CHECK_THROW(ui.parseCommandLine(argc, const_cast<char**>(argv)), runtime_error);
    }
}

SUITE(AdditionalTests) {
    TEST_FIXTURE(UserInterfaceFixture, TestDefaultValues) {
        // Проверка значений по умолчанию
        UserInterface ui2;
        auto params = ui2.getParams();
        CHECK_EQUAL("input.txt", params.inputFile);
        CHECK_EQUAL("output.bin", params.outputFile);
        CHECK_EQUAL("127.0.0.1", params.serverAddress);
        CHECK_EQUAL(33333, params.serverPort);
        CHECK_EQUAL("user", params.username);
        CHECK_EQUAL("P@ssW0rd", params.password);
    }
    TEST_FIXTURE(UserInterfaceFixture, TestNegativePort) {
        const char* argv[] = {"test", "-a", "127.0.0.1", "-p", "-1", nullptr};
        int argc = sizeof(argv)/sizeof(argv[0]) - 1;
        CHECK_THROW(ui.parseCommandLine(argc, const_cast<char**>(argv)), runtime_error);
    }
    TEST_FIXTURE(UserInterfaceFixture, TestZeroPort) {
        const char* argv[] = {"test", "-a", "127.0.0.1", "-p", "0", nullptr};
        int argc = sizeof(argv)/sizeof(argv[0]) - 1;
        CHECK_THROW(ui.parseCommandLine(argc, const_cast<char**>(argv)), runtime_error);
    }
}
// ГЛАВНАЯ ФУНКЦИЯ
int main() {
    cout << "   МОДУЛЬНОЕ ТЕСТИРОВАНИЕ " << endl;
    // Простой запуск всех тестов
    return UnitTest::RunAllTests();
}