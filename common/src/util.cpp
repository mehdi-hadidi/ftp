#include "util.hpp"

#include <string>

void mh::util::to_upper(std::string& str)
{
    for(char& ch : str)
    {
        if(ch >= 0x61 && ch <= 0x7A)
        {
            ch -= 0x20;
        }
    }
}


bool mh::util::byte_extraction(unsigned int port , unsigned char& hbo , unsigned char& lbo)
{
    if(port > 65535)
    {
        return false;
    }
    hbo = port >> 8;
    lbo = port & 0xFF;
    return true;
}