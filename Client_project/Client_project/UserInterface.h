#pragma once
#include <string>
using namespace std;

struct ConnectionParams {
    string inputFile;        
    string outputFile;       
    string serverAddress;    
    int serverPort;               
    string username;         
    string password;         
    string configFile;       
};


class UserInterface {
private:
    ConnectionParams params;      
    
public:
    UserInterface();
    bool parseCommandLine(int argc, char** argv);  // Разбор командной строки
    ConnectionParams getParams() const { return params; }  // Получение параметров
    string getHelp() const;  // Получение справки
};