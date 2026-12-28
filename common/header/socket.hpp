#pragma once

#include <netinet/in.h>
#include <cstdint>
#include <sys/types.h>
#include <string>
#include <memory>

namespace mh
{

  
    struct address            
    {
        std::string ip;
        uint16_t port = 0;
    };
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
            bool receive_ftp_message(int client_fd , std::string& msg);
            uint16_t port() const;
            socket(const socket&) = delete;
            socket& operator=(const socket&) = delete;
            ~socket();
        
                
    };
    struct session
    {
        int client_fd = -1;                  // control connection, set in main.cpp
        std::unique_ptr<socket> data;    // set by PASV, used by LIST
    };

    address local_address(int fd);



}