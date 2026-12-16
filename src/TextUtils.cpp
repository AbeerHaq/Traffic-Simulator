#include "TextUtils.h"
#include <cctype>
#include <iomanip>
#include <sstream>

std::string cleanName(const std::string& text)
{
    size_t first = text.find_first_not_of(" \t\r\n");
    if (first == std::string::npos)
        return "";
    size_t last = text.find_last_not_of(" \t\r\n");

    std::string result;
    for (size_t i = first; i <= last; i++)
    {
        char c = text[i];
        if (c == ' ')
            c = '_';
        else
            c = (char)std::tolower((unsigned char)c);
        result += c;
    }
    return result;
}

std::string prettyName(const std::string& name)
{
    std::string result = name;
    for (size_t i = 0; i < result.size(); i++)
    {
        if (result[i] == '_')
            result[i] = ' ';
    }
    return result;
}

std::string formatMinutes(float minutes)
{
    std::ostringstream out;
    out << std::fixed << std::setprecision(1) << minutes;
    return out.str();
}

std::string hourText(int hour)
{
    std::ostringstream out;
    out << std::setw(2) << std::setfill('0') << hour << ":00";
    return out.str();
}

std::string levelName(int level)
{
    if (level == LEVEL_BUSY) return "Busy";
    if (level == LEVEL_JAMMED) return "Jammed";
    return "Free";
}

std::string requestName(RequestType type)
{
    if (type == FIRE) return "Fire truck";
    if (type == POLICE) return "Police car";
    return "Ambulance";
}

std::string requestCode(RequestType type)
{
    if (type == FIRE) return "FIRE";
    if (type == POLICE) return "POLICE";
    return "AMBULANCE";
}

bool parseRequestCode(const std::string& code, RequestType& type)
{
    if (code == "AMBULANCE") { type = AMBULANCE; return true; }
    if (code == "FIRE")      { type = FIRE;      return true; }
    if (code == "POLICE")    { type = POLICE;    return true; }
    return false;
}
