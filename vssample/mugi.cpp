#include <iostream>
#include <cstdlib>
#include <string>

int main() {
    std::string baseIP = "192.168.1.";
    for (int i = 1; i <= 254; i++) {
        std::string ip = baseIP + std::to_string(i);
        std::string command = "ping -c 1 -W 1 " + ip + " > /dev/null 2>&1";
        int result = system(command.c_str());
        if (result == 0) {
            std::cout << "Active IP: " << ip << std::endl;
        }
    }
    return 0;
}
