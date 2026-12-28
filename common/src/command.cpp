#include "command.hpp"
#include "util.hpp"
#include <string>
#include <iostream>
#include "constant.hpp"
#include <cstring>
#include <functional>
#include <algorithm>
#include "socket.hpp"

namespace mh
{
    namespace 
    {

        constexpr command_entry command_table[] = {
            {command::USER, "USER" , true , user},
            {command::PASS, "PASS" , true , password},
            {command::SYST, "SYST" , false, syst},
            {command::FEAT, "FEAT" , false, feat},
            {command::PASV, "PASV" , false, pasv},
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
        if (arg == "mehdi") 
        {
            return mh::COMMAD_USER_ACCEPTED_PASS_NEEDED;
        }
    }

    std::string password(mh::session& session,std::string_view arg)
    {
        if (arg == "mehdi") 
        {
            return mh::CMD_LOGIN_SUCCESSFUL;
        }

        return "UNKNOWN";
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

        address address = mh::local_address(session.client_fd);
        std::cout << "ip: " << address.ip << "\n"
                  << "port: " << session.data->port() << "\n";   

        //std::string reply = "220 Welcome\r\n";
        //data.send(client_fd, reply.data(), reply.size());

  
    }

    std::string invoke_command(mh::session& cur_sess, const char* str_cmd)
    {
        std::cout << "invoke_command....\n";

        char strCommand[10] = {};
        char strArg[10] = {};
        std::sscanf((char* )str_cmd , "%s %s" , strCommand , strArg);
        
        auto ce = std::find_if(command_table , 
                               std::end(command_table) , 
                               [=](const command_entry& ce) {
            if(!std::strcmp(ce.txt ,strCommand))
            {
                return true;
            } 
            return false;
           
        }); 

        return ce->FUNCPTR(cur_sess , strArg);
    } 

} // namespace mh

 


