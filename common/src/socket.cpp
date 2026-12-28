#include "socket.hpp"
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/select.h>
#include <sys/socket.h>
#include <unistd.h>

#include <cstdio>
#include <cstdlib>
#include <map>
#include <string>
#include <iostream>
#include <cmath>
#include <cstring>
#include <memory>

mh::socket::socket(uint16_t port) : port_{port} {}

bool mh::socket::start()
{
    if (listen_fd >= 0) {
        fprintf(stderr, "start: already listening (fd %d)\n", listen_fd);
        return false;
    }
    listen_fd = ::socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd < 0) 
    { 
        perror("socket"); 
        return false; 
    }

    int yes = 1;
    setsockopt(listen_fd, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof yes);

    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(port_);

    if (bind(listen_fd, (sockaddr*)&addr, sizeof addr) < 0) 
    { 
        perror("bind");
        stop();
        return false;
    }
    if (listen(listen_fd, 16) < 0) 
    { 
        perror("listen"); 
        stop(); 
        return false; 
    }
    printf("listening on port %u (listen fd = %d)\n", port_, listen_fd);
    return true;
}

int mh::socket::accept()
{
    if (listen_fd < 0)
    {
        fprintf(stderr, "accept: server not started\n");
        return -1;
    }

    int client_fd = ::accept(listen_fd, nullptr, nullptr);   // blocks until a client connects
    if (client_fd < 0)
    {
        perror("accept");
        return -1;
    }
    return client_fd;
}
void mh::socket::close_client(int client_fd)
{
    if (client_fd >= 0)
    {
        ::close(client_fd);
    }
}

bool mh::socket::send(int client_fd , const char* buff, size_t size)
{
    // example
    // 100 bytes need to be sent
    // 1st try sends 15 bytes
    // 2nd try sends 22 bytes
    // 3rd try sends 63 bytes

    size_t sent_size = 0;
    while(sent_size < size)
    {
        ssize_t s = ::send(client_fd , buff + sent_size , size - sent_size , MSG_NOSIGNAL);
        if(s < 0)
        {
            return false;
        }
        sent_size += s;
        
    }
    return true;
}

bool mh::socket::receive(int client_fd, unsigned char* buff, size_t size)
{
    // example
    // 100 bytes need to be received
    // 1st 15 received
    // 2nd 22 received
    // 3rd 63 received

    ssize_t rec_size = 0;
    while(rec_size < size)
    {
        ssize_t s = ::recv(client_fd, buff + rec_size, size - rec_size, 0);
        if (s < 0)
        {
            return false;      // error
        }
        if (s == 0)
        {
            return false;      // client closed before all bytes arrived
        }
        rec_size += s;
    }

    return true;

}

bool mh::socket::receive_message(int client_fd , std::string& msg)
{
    //4 bytes for length
    unsigned char head_buff[4] = {0x00};
    if( receive(client_fd , head_buff , 4) ) 
    {
        uint32_t header_len{};

        std::memcpy(&header_len , head_buff  , 4);
        header_len = ntohl(header_len); // this pc is little endian

        msg.resize(header_len);
        
        if (header_len > 1024 * 1024)   // 1 MB limit
        {
            return false;               // refuse: too big, or a bad client
        }

        // receive content
        if(!receive(client_fd , (unsigned char*)msg.data() , header_len) )
        {
            return false;
        }
        return true;
    }
    return false;
}

bool mh::socket::receive_ftp_message(int client_fd , std::string& msg)
{
    char buff[1024] = {};
    int max_size = sizeof buff - 1;
    int size = 0;
    while(std::strstr(buff , "\r\n") == nullptr)
    {
        if(size >= max_size)
        {
            return false;
        }
        ssize_t s = ::recv(client_fd, buff + size, max_size - size, 0);
        if (s < 0)
        {
            return false;      // error
        }
        if (s == 0)
        {
            return false;      // client closed before all bytes arrived
        }
        size += s;
    }
    std::cout << "receive_ftp_message->" << buff << "\n";
    char* end = std::strstr(buff , "\r\n");
    msg.assign(buff , end);      // the line, without \r\n

    return true;
}

mh::address mh::local_address(int fd)
{
    sockaddr_in a{};
    socklen_t len = sizeof a;
    if(getsockname(fd, (sockaddr*)&a, &len) < 0)
    {
        return {};        // empty ip, port 0
    }
    return { inet_ntoa(a.sin_addr), ntohs(a.sin_port) };
}

uint16_t mh::socket::port() const
{
    return mh::local_address(listen_fd).port;
}

void mh::socket::stop()
{
    if (listen_fd >= 0) {
        close(listen_fd);
        listen_fd = -1;
        printf("port closed\n");
    }
}

mh::socket::~socket()
{
    stop();
}



