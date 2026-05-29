#ifndef HARMONIES_HARMONIESEXCEPTION_HHE
#define HARMONIES_HARMONIESEXCEPTION_HHE

#include <cstring>
#include <string>

class HarmoniesException {
private:
    char info [256];
public:
    HarmoniesException(const char* str){
        std::strncpy(info, str, 255);
        info[255] = '\0';
    }
    HarmoniesException(const std::string& str){
        std::strncpy(info, str.c_str(), 255);
        info[255] = '\0';
    }
    const char* getInfo() const {return info;}

    ~HarmoniesException()=default;
    HarmoniesException& operator=(const HarmoniesException& h)=default;
    HarmoniesException(const HarmoniesException& h)=default;
};

#endif