#include "UserInterface.h"
#include <iostream>
#include <sstream>

UserInterface::UserInterface() 
    : desc("Allowed options") {
    
    // Добавление параметров в парсер командной строки
    desc.add_options()
        ("help,h", "Show help")
        ("input,i", 
         po::value<std::string>(&params.inputFile)->default_value("input.txt"),
         "Set input text file name")
        ("output,o",
         po::value<std::string>(&params.outputFile)->default_value("output.bin"),
         "Set output binary file name")
        ("address,a",
         po::value<std::string>(&params.serverAddress)->default_value("127.0.0.1"),
         "Set server address")
        ("port,P",
         po::value<int>(&params.serverPort)->default_value(33333),
         "Set server port")
        ("user,u",
         po::value<std::string>(&params.username)->default_value("user"),
         "Set user name")
        ("password,p",
         po::value<std::string>(&params.password)->default_value("P@ssW0rd"),
         "Set password");
}

bool UserInterface::parseCommandLine(int argc, char** argv) {
    try {
        // Парсинг командной строки
        po::store(po::parse_command_line(argc, argv, desc), vm);
        
        // Обрабатываем --help до вызова notify
        if (vm.count("help")) {
            return false;
        }
        
        // Присвоение значений по умолчанию и возбуждение исключений
        po::notify(vm);
        
        return true;
        
    } catch (const po::error& e) {
        std::cerr << "Error parsing command line: " << e.what() << std::endl;
        std::cerr << "Use -h for help" << std::endl;
        throw;
    }
}

std::string UserInterface::getHelp() const {
    std::ostringstream ss;
    ss << "Client application for vector calculations\n\n";
    ss << "Compatible with test server on port 33333\n";
    ss << "Default credentials: user/P@ssW0rd\n";
    ss << "Uses server-side salt authentication only\n\n";
    ss << desc;
    ss << "\nExamples:\n";
    ss << "  " << "client -a 127.0.0.1 -u user -p P@ssW0rd -i vectors.txt -o results.bin\n";
    ss << "  " << "client --address localhost --port 33333 --user user --password P@ssW0rd\n";
    ss << "\nTest server must be started with:\n";
    ss << "  " << "./server_static -T uint64_t -H SHA1 -S server\n";
    return ss.str();
}