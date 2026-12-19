#include <iostream>
#include <thread>
#include <windows.h>
#include <chrono>

int clients = 0;
const int maxcl = 10;
bool Arrived = false;

void client() {
    for (int i = 0; i < maxcl; i++) {
        std::this_thread::sleep_for(std::chrono::seconds(1));
        {
            clients++;
            std::cout << "Клиент. В очереди: " << clients << "\n";
        }
    }
    Arrived = true;
}

void oper() {
    while (true) {
        bool done = false;
        std::this_thread::sleep_for(std::chrono::seconds(2));
        {
            if (clients > 0) {
                clients--;
                std::cout << "Операционист. Осталось: " << clients << "\n";
            }
            done = Arrived && clients == 0;
        }
        if (done) break;
    }
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    std::thread t1(client);
    std::thread t2(oper);

    t1.join();
    t2.join();

    std::cout << "Клиентов нет.\n";
    return 0;
}
