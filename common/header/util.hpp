#pragma once

#include <string>

namespace mh
{
    class util
    {
        public:
            static void to_upper(std::string& str);
            /// @brief 
            /// @param port IN  - port number
            /// @param hbo  OUT - high byte order  
            /// @param lbo  OUT - low byte order
            /// @return 
            static bool byte_extraction(unsigned int port , unsigned char& hbo , unsigned char& lbo);
            static bool byte_packing(unsigned char h , unsigned char l , unsigned int& port );
        };
}