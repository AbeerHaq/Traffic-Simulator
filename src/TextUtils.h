#ifndef TEXTUTILS_H
#define TEXTUTILS_H

#include <string>
#include "Config.h"

std::string cleanName(const std::string& text);
std::string prettyName(const std::string& name);
std::string formatMinutes(float minutes);
std::string hourText(int hour);
std::string levelName(int level);
std::string requestName(RequestType type);
std::string requestCode(RequestType type);
bool parseRequestCode(const std::string& code, RequestType& type);

#endif
