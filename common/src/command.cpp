#include "command.hpp"
#include "util.hpp"
#include <string>
#include <iostream>
#include "constant.hpp"
#include <cstring>
#include <functional>
#include <algorithm>
#include "socket.hpp"
#include <sstream>
#include <filesystem>
#include <fstream>

namespace mh
{
    namespace 
    {

        constexpr command_entry command_table[] = {
            {command::USER, "USER" , true , user},
            {command::PASS, "PASS" , true , pass},
            {command::SYST, "SYST" , false, syst},
            {command::FEAT, "FEAT" , false, feat},
            {command::PASV, "PASV" , false, pasv},
            {command::LIST, "LIST" , false, list},
            {command::RETR, "RETR" , false, retr},
            {command::OPTS, "OPTS" , true, nullptr},
            {command::AUTH, "AUTH" , true, nullptr},
            {command::NOOP, "NOOP" , false, nullptr},
            {command::QUIT, "QUIT" , false, nullptr},
        };
    }

    bool validate_command(std::string& cmd , std::string_view arg)
    {
       // char* spos = std::strchr(cmd , 0x20); // find the sapce
        

        for(const auto& entry : command_table)
        {
            mh::util::to_upper(cmd);
            if(entry.txt == cmd)
            {
                if(entry.has_arg && arg.empty() ||
                   !entry.has_arg && !arg.empty())
                {
                    return false;
                }
                return true;
            }
        }
        
        return false;
    }

    std::string to_string(command cmd)
    {
        for(const auto& entry : command_table)
        {
            if(entry.cmd == cmd)
            {
                return entry.txt;
            }
        }
        return "";   // UNKNOWN is not in the table
    }

    std::string make_command(command cmd, std::string_view arg)
    {
        std::string text = to_string(cmd);
        if(!arg.empty())
        {
            text += mh::SPACE;
            text += arg;
        }
        return text;
    }

    std::string user(mh::session& session, std::string_view arg)
    {
        return arg == "test" ? mh::COMMAD_USER_ACCEPTED_PASS_NEEDED
                             : "530 Login incorrect\r\n";
       
    }

    std::string pass(mh::session& session,std::string_view arg)
    {
        return arg == "test" ? mh::CMD_LOGIN_SUCCESSFUL
                             : "UNKNOWN";
    }

    std::string syst(mh::session& session,std::string_view arg)
    {

        return mh::CMD_SYST;
    }

    std::string feat(mh::session& session,std::string_view arg)
    {

        return mh::CMD_FEAT;
    }
    std::string pasv(mh::session& session, std::string_view arg)
    {
        session.data = std::make_unique<mh::socket>(0);
        if(!session.data->start())
        {
             session.data.reset();
             return "425 Can't open data connection\r\n";
        }
        unsigned int data_port = session.data->port();
        address address = mh::local_address(session.client_fd);

        std::cout << "data_port: " << data_port << "\n";

        unsigned char h{};
        unsigned char l{};
        mh::util::byte_extraction(data_port , h , l);

        std::replace(address.ip.begin() , address.ip.end() , '.' , ',');          

        std::ostringstream out;
        out << "227 Entering Passive Mode (" << address.ip << "," << +h << "," << +l << ")\r\n";

        return out.str();
  
    }

    std::string list(mh::session& session, std::string_view arg)
    {
        std::string files = "three.png\r\none.txt\r\ntwo.jpg\r\n";

        std::string start = "150 Here comes the directory listing\r\n";
        session.data->send(session.client_fd, start.data(), start.size());

        std::cout << "before client fd"  << "\n";
        int data_fd = session.data->accept();
        if(data_fd < 0)
        {
            session.data.reset();
            return "425 Can't open data connection\r\n";
        }

        std::cout << "client fd: " << data_fd << "\n"; 

        session.data->send(data_fd , files.data() , files.length());
        session.data->close_client(data_fd);   // tells the client: end of list
        session.data.reset();                  // this PASV is used up

       
        return "226 Transfer complete\r\n";
    }
    std::string retr(mh::session& session,std::string_view arg)
    {

        std::filesystem::path path = "../ftp_storage/one.txt";

        std::ifstream file(path, std::ios::binary);

        char buffer[4096]{};

        file.read(buffer, sizeof(buffer));
        auto size = std::filesystem::file_size(path);
        
        std::string start = "150 Here comes the directory listing\r\n";
        session.data->send(session.client_fd, start.data(), start.size());

        std::cout << "before client fd"  << "\n";
        int data_fd = session.data->accept();
        if(data_fd < 0)
        {
            session.data.reset();
            return "425 Can't open data connection\r\n";
        }

        std::cout << "client fd: " << data_fd << "\n"; 

        session.data->send(data_fd , buffer , size);
        session.data->close_client(data_fd);   // tells the client: end of list
        session.data.reset();                  // this PASV is used up

       
        return "226 Transfer complete\r\n";
    }


    std::string invoke_command(mh::session& cur_sess, const char* str_cmd)
    {
        std::cout << "invoke_command....\n";

        char strCommand[10] = {};
        char strArg[10] = {};
        std::sscanf((char* )str_cmd , "%s %s" , strCommand , strArg);
        
        const mh::command_entry* end = std::end(command_table);

        auto ce = std::find_if(command_table , end , [&strCommand](const command_entry& ce) 
        {
            return !std::strcmp(ce.txt ,strCommand) ? true : false;
        }); 

        if(ce == end || ce->FUNCPTR == nullptr)
        {
            return "530 command not found\r\n";
        }

        return ce->FUNCPTR(cur_sess , strArg);
    } 

} // namespace mh

 


