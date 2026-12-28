#include "socket.hpp"

#include <iostream>
#include <string>
#include "constant.hpp"
#include "command.hpp"




int main()
{
    mh::socket server(3000);
    if(!server.start())
    {
        return 1;
    }

    while(true)
    {
        int client_fd = server.accept();
        if(client_fd < 0)
        {
            continue;   // this client failed, wait for the next one
        }

        std::string reply = "220 Welcome\r\n";
        server.send(client_fd, reply.data(), reply.size());

        bool isLoggedin = {false};

        mh::session session {client_fd};

        std::string msg;
        while(server.receive_ftp_message(client_fd, msg))
        {
            std::cout << "client sent: " << msg << "\n";
            reply = mh::invoke_command(session , msg.data());
            std::cout << "reply: " << reply << "\n";


            server.send(client_fd, reply.data(), reply.size());
        }

        server.close_client(client_fd);
    }
}