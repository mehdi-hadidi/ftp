#pragma once

#include <string_view>
#include <string>
#include "socket.hpp"

namespace mh
{
    enum class command
    {
        USER,
        PASS,
        SYST,
        FEAT,
        PASV,
        LIST,
        OPTS,
        AUTH,
        NOOP,
        RETR,
        QUIT,
        UNKNOWN
    };
    struct command_entry
        {
            mh::command cmd;
            const char* txt;
            bool has_arg = false;
            std::string (*FUNCPTR)(mh::session& , std::string_view) = nullptr;
        };

    bool validate_command(std::string& cmd , std::string_view arg);
    std::string to_string(command cmd);
    std::string make_command(command cmd, std::string_view arg = "");

    std::string invoke_command(mh::session& cur_sess, const char* str_cmd);
    std::string user(mh::session& , std::string_view);
    std::string pass(mh::session& , std::string_view);
    std::string syst(mh::session& , std::string_view);
    std::string feat(mh::session& , std::string_view);
    std::string pasv(mh::session& , std::string_view);
    std::string list(mh::session& , std::string_view arg);
    std::string retr(mh::session& , std::string_view arg);
    



    
   
}