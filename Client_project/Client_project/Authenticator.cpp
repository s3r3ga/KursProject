#include "Authenticator.h"
#include <cryptopp/sha.h>
#include <cryptopp/hex.h>

std::string Authenticator::processSaltAndCreateHash(const std::string& salt, const std::string& password) {
    std::string data = salt + password;
    return computeSHA1Hash(data);
}

bool Authenticator::processAuthResult(const std::string& response) {
    return response == "OK";
}

std::string Authenticator::computeSHA1Hash(const std::string& data) {
    using namespace CryptoPP;
    
    SHA1 sha1;
    std::string hash;
    
    StringSource(data, true,
        new HashFilter(sha1,
            new HexEncoder(
                new StringSink(hash))));
    
    return hash;
}