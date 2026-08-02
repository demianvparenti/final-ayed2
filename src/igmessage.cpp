#include "../include/igmessage.hpp"
#include <iostream>
using namespace std;

IGMessage::IGMessage() {}

void IGMessage::sendMessage(const std::string &message)
{
    cout << "[Instagram] " << message << endl;
}