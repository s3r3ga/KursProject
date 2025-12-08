#include "../UserInterface.h"
#include "../FileHandler.h"
#include "../Authenticator.h" 
#include "../ConnectionManager.h" 
#include <UnitTest++/UnitTest++.h>
#include <iostream>
#include <fstream>
#include <sstream>
#include <cstring>
#include <vector>
#include <openssl/sha.h>
using namespace std;
// Фикстура для UserInterface
struct UserInterfaceFixture {
    UserInterface ui;
};
// Фикстура для текстовых файлов
struct TextFileFixture {
    string filename;
    TextFileFixture() : filename("test_vectors.txt") {
        ofstream file(filename);
        file << "1 2 3 4 5\n";
        file << "10 20 30\n";
        file << "100 200 300 400 500\n";
        file.close();
    }
    ~TextFileFixture() {
        remove(filename.c_str());
    }
};
// Фикстура для двоичных файлов
struct BinaryFileFixture {
    string filename;
    vector<uint64_t> test_data;
    BinaryFileFixture() : filename("test_output.bin") {
        test_data = {1, 2, 3, 4, 5, 100, 200, 300, 400, 500};
    }
    ~BinaryFileFixture() {
        remove(filename.c_str());
    }
};
// Фикстура для файла учетных данных
struct CredentialsFileFixture {
    string filename;
    CredentialsFileFixture() : filename("test_creds.txt") {
        ofstream file(filename);
        file << "testuser:testpassword123\n";
        file.close();
    }
    ~CredentialsFileFixture() {
        remove(filename.c_str());
    }
};
// Тестирование справки
SUITE(UserInterfaceHelpTests) {
    TEST_FIXTURE(UserInterfaceFixture, HelpShort) {
        const char* argv[] = {"test", "-h", nullptr};
        int argc = sizeof(argv)/sizeof(argv[0]) - 1;
        CHECK(!ui.parseCommandLine(argc, const_cast<char**>(argv)));
        CHECK(!ui.getHelp().empty());
    }
    TEST_FIXTURE(UserInterfaceFixture, HelpLong) {
        const char* argv[] = {"test", "--help", nullptr};
        int argc = sizeof(argv)/sizeof(argv[0]) - 1;
        CHECK(!ui.parseCommandLine(argc, const_cast<char**>(argv)));
        CHECK(!ui.getHelp().empty());
    }
    TEST_FIXTURE(UserInterfaceFixture, HelpWithAddress) {
        const char* argv[] = {"test", "-h", "-a", "127.0.0.1", nullptr};
        int argc = sizeof(argv)/sizeof(argv[0]) - 1;
        CHECK(!ui.parseCommandLine(argc, const_cast<char**>(argv)));
        CHECK(!ui.getHelp().empty());
    }
    
    TEST_FIXTURE(UserInterfaceFixture, AddressWithHelp) {
        const char* argv[] = {"test", "-a", "127.0.0.1", "-h", nullptr};
        int argc = sizeof(argv)/sizeof(argv[0]) - 1;
        CHECK(!ui.parseCommandLine(argc, const_cast<char**>(argv)));
        CHECK(!ui.getHelp().empty());
    }
}

// Тестирование рабочих параметров
SUITE(UserInterfaceWorkingParamsTests) {
    TEST_FIXTURE(UserInterfaceFixture, BasicParamsShort) {
        const char* argv[] = {"test", "-a", "127.0.0.1", "-i", "input.txt", "-o", "output.bin", nullptr};
        int argc = sizeof(argv)/sizeof(argv[0]) - 1;
        CHECK(ui.parseCommandLine(argc, const_cast<char**>(argv)));
        auto params = ui.getParams();
        CHECK_EQUAL("127.0.0.1", params.serverAddress);
        CHECK_EQUAL("input.txt", params.inputFile);
        CHECK_EQUAL("output.bin", params.outputFile);
        CHECK_EQUAL(33333, params.serverPort);
        CHECK_EQUAL("user", params.username);
    }
    
    TEST_FIXTURE(UserInterfaceFixture, BasicParamsLong) {
        const char* argv[] = {"test", "--address", "127.0.0.1", "--input", "input.txt", "--output", "output.bin", nullptr};
        int argc = sizeof(argv)/sizeof(argv[0]) - 1;
        CHECK(ui.parseCommandLine(argc, const_cast<char**>(argv)));
        auto params = ui.getParams();
        CHECK_EQUAL("127.0.0.1", params.serverAddress);
        CHECK_EQUAL("input.txt", params.inputFile);
        CHECK_EQUAL("output.bin", params.outputFile);
    }
    
    TEST_FIXTURE(UserInterfaceFixture, WithUserAndPort) {
        const char* argv[] = {"test", "-a", "192.168.1.100", "-p", "44444", 
                              "-i", "data.txt", "-o", "result.bin", 
                              "-u", "admin", nullptr};
        int argc = sizeof(argv)/sizeof(argv[0]) - 1;
        CHECK(ui.parseCommandLine(argc, const_cast<char**>(argv)));
        auto params = ui.getParams();
        CHECK_EQUAL("192.168.1.100", params.serverAddress);
        CHECK_EQUAL(44444, params.serverPort);
        CHECK_EQUAL("data.txt", params.inputFile);
        CHECK_EQUAL("result.bin", params.outputFile);
        CHECK_EQUAL("admin", params.username);
    }
}

// Тестирование исключений
SUITE(UserInterfaceExceptionTests) {
    TEST_FIXTURE(UserInterfaceFixture, UnknownParameter) {
        const char* argv[] = {"test", "-a", "127.0.0.1", "-x", nullptr};
        int argc = sizeof(argv)/sizeof(argv[0]) - 1;
        CHECK_THROW(ui.parseCommandLine(argc, const_cast<char**>(argv)), runtime_error);
    }
    
    TEST_FIXTURE(UserInterfaceFixture, InvalidPort) {
        const char* argv[] = {"test", "-a", "127.0.0.1", "-p", "70000", nullptr};
        int argc = sizeof(argv)/sizeof(argv[0]) - 1;
        CHECK_THROW(ui.parseCommandLine(argc, const_cast<char**>(argv)), runtime_error);
    }
    
    TEST_FIXTURE(UserInterfaceFixture, NegativePort) {
        const char* argv[] = {"test", "-a", "127.0.0.1", "-p", "-1", nullptr};
        int argc = sizeof(argv)/sizeof(argv[0]) - 1;
        CHECK_THROW(ui.parseCommandLine(argc, const_cast<char**>(argv)), runtime_error);
    }
    
    TEST_FIXTURE(UserInterfaceFixture, ZeroPort) {
        const char* argv[] = {"test", "-a", "127.0.0.1", "-p", "0", nullptr};
        int argc = sizeof(argv)/sizeof(argv[0]) - 1;
        CHECK_THROW(ui.parseCommandLine(argc, const_cast<char**>(argv)), runtime_error);
    }
}

SUITE(FileHandlerTextTests) {
    TEST_FIXTURE(TextFileFixture, ReadValidTextFile) {
        auto vectors = FileHandler::readTextFile(filename);
        
        CHECK_EQUAL(3, vectors.size());
        CHECK_EQUAL(5, vectors[0].size());
        CHECK_EQUAL(3, vectors[1].size());
        CHECK_EQUAL(5, vectors[2].size());
        
        CHECK_EQUAL(1, vectors[0][0]);
        CHECK_EQUAL(5, vectors[0][4]);
        CHECK_EQUAL(10, vectors[1][0]);
        CHECK_EQUAL(30, vectors[1][2]);
        CHECK_EQUAL(100, vectors[2][0]);
        CHECK_EQUAL(500, vectors[2][4]);
    }
    
    TEST_FIXTURE(TextFileFixture, ReadTextFileWithEmptyLines) {
        ofstream file(filename, ios::app);
        file << "\n\n";
        file << "999 888 777\n";
        file.close();
        
        auto vectors = FileHandler::readTextFile(filename);
        CHECK_EQUAL(4, vectors.size());
        CHECK_EQUAL(3, vectors[3].size());
        CHECK_EQUAL(999, vectors[3][0]);
        CHECK_EQUAL(777, vectors[3][2]);
    }
    
    TEST(ReadNonExistentTextFile) {
        CHECK_THROW(FileHandler::readTextFile("nonexistent_file_xyz123.txt"), runtime_error);
    }
}

SUITE(FileHandlerBinaryTests) {
    TEST_FIXTURE(BinaryFileFixture, WriteBinaryFileValid) {
        FileHandler::writeBinaryFile(filename, test_data);
        
        ifstream file(filename, ios::binary | ios::ate);
        CHECK(file.is_open());
        
        streamsize size = file.tellg();
        file.close();
        
        uint64_t expected_size = sizeof(uint32_t) + test_data.size() * sizeof(uint64_t);
        CHECK_EQUAL(expected_size, size);
    }
    
    TEST_FIXTURE(BinaryFileFixture, WriteEmptyBinaryFile) {
        vector<uint64_t> empty_data;
        FileHandler::writeBinaryFile("test_empty.bin", empty_data);
        
        ifstream file("test_empty.bin", ios::binary | ios::ate);
        CHECK(file.is_open());
        
        streamsize size = file.tellg();
        file.close();
        
        CHECK_EQUAL(sizeof(uint32_t), size);
        
        remove("test_empty.bin");
    }
}

SUITE(FileHandlerCredentialsTests) {
    TEST_FIXTURE(CredentialsFileFixture, ReadCredentialsValid) {
        auto creds = FileHandler::readCredentials(filename);
        CHECK_EQUAL("testuser", creds.first);
        CHECK_EQUAL("testpassword123", creds.second);
    }
    
    TEST(ReadCredentialsNonExistent) {
        CHECK_THROW(FileHandler::readCredentials("nonexistent_credentials.txt"), runtime_error);
    }
    
    TEST_FIXTURE(CredentialsFileFixture, ReadCredentialsInvalidFormat) {
        ofstream file(filename);
        file << "nocolonseparator\n";
        file.close();
        
        CHECK_THROW(FileHandler::readCredentials(filename), runtime_error);
    }
    
    TEST_FIXTURE(CredentialsFileFixture, ReadCredentialsEmptyFile) {
        ofstream file(filename);
        file.close();
        
        CHECK_THROW(FileHandler::readCredentials(filename), runtime_error);
    }
}

SUITE(AuthenticatorTests) {
    TEST(ProcessSaltAndCreateHashValid) {
        Authenticator auth;
        string salt = "4F9C429F5C6884DB726445BE";
        string password = "SupErP@$$w0rd";
        
        string hash = auth.processSaltAndCreateHash(salt, password);
        
        CHECK(!hash.empty());
        CHECK_EQUAL(40, hash.length());
        
        for (char c : hash) {
            bool is_hex = (c >= '0' && c <= '9') || (c >= 'a' && c <= 'f');
            CHECK(is_hex);
        }
        
        string hash2 = auth.processSaltAndCreateHash(salt, password);
        CHECK_EQUAL(hash, hash2);
    }
    
    TEST(ProcessSaltAndCreateHashEmptySalt) {
        Authenticator auth;
        string salt = "";
        string password = "password";
        
        CHECK_THROW(auth.processSaltAndCreateHash(salt, password), runtime_error);
    }
    
    TEST(ProcessSaltAndCreateHashEmptyPassword) {
        Authenticator auth;
        string salt = "somesalt";
        string password = "";
        
        CHECK_THROW(auth.processSaltAndCreateHash(salt, password), runtime_error);
    }
    
    TEST(ProcessAuthResultOK) {
        Authenticator auth;
        CHECK(auth.processAuthResult("OK"));
    }
    
    TEST(ProcessAuthResultFail) {
        Authenticator auth;
        CHECK(!auth.processAuthResult("FAIL"));
        CHECK(!auth.processAuthResult("ERROR"));
    }
    
    TEST(ProcessAuthResultEmpty) {
        Authenticator auth;
        CHECK_THROW(auth.processAuthResult(""), runtime_error);
    }
}

SUITE(ConnectionManagerTests) {
    TEST(ConstructorDestructor) {
        ConnectionManager cm;
        CHECK(true);
    }
    
    TEST(ConnectInvalidAddressEmpty) {
        ConnectionManager cm;
        CHECK_THROW(cm.connect("", 12345), runtime_error);
    }
    
    TEST(ConnectInvalidPortZero) {
        ConnectionManager cm;
        CHECK_THROW(cm.connect("127.0.0.1", 0), runtime_error);
    }
    #include "../UserInterface.h"      // Изменено с ../Client_project/UserInterface.h
#include "../FileHandler.h"        // Изменено с ../Client_project/FileHandler.h
#include "../Authenticator.h"      // Изменено с ../Client_project/Authenticator.h
#include "../ConnectionManager.h"  // Изменено с ../Client_project/ConnectionManager.h
    TEST(ConnectInvalidPortTooHigh) {
        ConnectionManager cm;
        CHECK_THROW(cm.connect("127.0.0.1", 70000), runtime_error);
    }
}
SUITE(IntegrationTests) {
    TEST(UserInterfaceDefaultValues) {
        UserInterface ui;
        auto params = ui.getParams();
        
        CHECK_EQUAL("input.txt", params.inputFile);
        CHECK_EQUAL("output.bin", params.outputFile);
        CHECK_EQUAL("127.0.0.1", params.serverAddress);
        CHECK_EQUAL(33333, params.serverPort);
        CHECK_EQUAL("user", params.username);
        CHECK_EQUAL("P@ssW0rd", params.password);
        CHECK_EQUAL("config.txt", params.configFile);
    }
}
int main() {
    cout << "==========================================" << endl;
    cout << "   МОДУЛЬНОЕ ТЕСТИРОВАНИЕ КЛИЕНТА" << endl;
    cout << "==========================================" << endl;
    
    // Запуск всех тестов
    int result = UnitTest::RunAllTests();
    
    cout << endl;
    cout << "==========================================" << endl;
    
    // Очистка временных файлов
    const char* temp_files[] = {
        "test_vectors.txt", "test_output.bin", "test_creds.txt",
        "test_empty.bin", nullptr
    };
    
    for (int i = 0; temp_files[i] != nullptr; ++i) {
        remove(temp_files[i]);
    }
    
    return result;
}