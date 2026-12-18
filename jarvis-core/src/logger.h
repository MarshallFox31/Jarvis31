#pragma once

#include <string>


namespace logger {


void init();
void shutdown();

void info(std::string source, std::string text);
void error(std::string source, std::string text);

}
