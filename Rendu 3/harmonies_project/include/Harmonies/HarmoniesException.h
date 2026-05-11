#ifndef HARMONIES_HARMONIESEXCEPTION_HHE
#define HARMONIES_HARMONIESEXCEPTION_HHE

#include <cstring>

class HarmoniesException {
private:
    char info [256];
public:
    HarmoniesException(const char* str){std::strcpy(info,str);}
    const char* getInfo() const {return info;}

    ~HarmoniesException()=default;
    HarmoniesException operator=(const HarmoniesException& h)=delete;
    HarmoniesException(const HarmoniesException& h)=delete;
};

#endif