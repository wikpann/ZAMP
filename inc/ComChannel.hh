#ifndef COMCHANNEL_HH
#define COMCHANNEL_HH

#include <chrono>
#include <iostream>
#include <map>
#include <mutex>
#include <string>
#include <thread>

class ComChannel {
private:
    std::mutex _Guard;

public:
    void Print(const std::string &Msg);
};

#endif
