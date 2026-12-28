#pragma once

namespace mh
{
    inline constexpr char  SPACE = ' ';
    inline constexpr char* COMMAD_NOT_FOUND  = "502 Command not implemented\r\n";
    inline constexpr char* COMMAD_USER_ACCEPTED_PASS_NEEDED  = "331 Username accepted; password needed (PASS)\r\n";
    inline constexpr char* CMD_LOGIN_SUCCESSFUL  = "230 Login successful\r\n";
    inline constexpr char* CMD_CURRENT_PATH  = "257 \"/home/user\" is the current directory\r\n";
    inline constexpr char* CMD_FEAT =
        "211-Features:\r\n"
        " UTF8\r\n"
        " SIZE\r\n"
        " MDTM\r\n"
        "211 End\r\n";
    inline constexpr char* CMD_SYST = "215 UNIX Type: L8\r\n";
}