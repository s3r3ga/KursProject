#pragma once
#include <string>
#include <boost/program_options.hpp>

namespace po = boost::program_options;

struct ConnectionParams {
    std::string inputFile;
    std::string outputFile;
    std::string serverAddress;
    int serverPort;
    std::string username;
    std::string password;
};

class UserInterface {
private:
    po::options_description desc;
    po::variables_map vm;
    ConnectionParams params;
    
public:
    UserInterface();
    bool parseCommandLine(int argc, char** argv);
    ConnectionParams getParams() const { return params; }
    std::string getHelp() const;
};