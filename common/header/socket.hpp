#pragma once

#include <netinet/in.h>
#include <cstdint>
#include <sys/types.h>
#include <string>

namespace mh
{
    class socket
    {
        private:
            int listen_fd{-1};
            sockaddr_in addr{};
            uint16_t port_;
        public:
            socket(uint16_t port = 3000);
            bool start();
            void close_client(int client_fd);
            int accept();
            void stop();
            bool send(int client_fd , const char* buff, size_t size);
            bool receive(int client_fd, unsigned char* buff, size_t size);
            bool send_message(int client_fd , const std::string& msg);
            bool receive_message(int client_fd , std::string& msg);
            socket(const socket&) = delete;
            socket& operator=(const socket&) = delete;
            ~socket();
        
                
    };

}