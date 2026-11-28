#include "ComChannel.hh"

void ComChannel::Print(const std::string &Msg)
{
    std::lock_guard<std::mutex> Lock(_Guard);
    std::cout << Msg << std::endl;
}