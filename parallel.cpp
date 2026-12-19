#include <iostream>
#include <vector>
#include <thread>
#include <chrono>
#include <iomanip>
#include <windows.h>

using namespace std;

vector<int> V1;
vector<int> V2;
vector<int> V3;

bool threadsStarted = false;

void started(const int* sizes, int count)
 {
                                                                                                    //Пришлось в отдельный поток выводить сюда
    std::cout << "Доступно аппаратных ядер: " << std::thread::hardware_concurrency() << "\n\n";
    std::cout << "\t\t";
    for (int i = 0; i < count; ++i) {
        std::cout << sizes[i] << "\t\t";
    }
    std::cout << std::endl;
}

void sum(vector<int> A, vector<int> B, vector<int> C, int start, int end)
{
    for (int i = start; i < end; i++) {
        C[i] = A[i] + B[i];
    }
}

void vecThread(int numThreads) {
    int n = static_cast<int>(V1.size());
    int threads = std::thread::hardware_concurrency();

    int block = n / threads;
    int block_rest = n % threads;
    int begin = 0;

    vector<thread> VT;
    VT.reserve(std::thread::hardware_concurrency());

    for (int i = 0; i < std::thread::hardware_concurrency(); i++) {
                                                                                                    // Сюда где создается поток не получается сделать
        int beg = block + (i < block_rest ? 1 : 0);                                                 // поток начинается отсюда а перед ним выводится 
        int end = begin + beg;                                                                      // массив из 1000, 10000, 100000, 1000000
                                                                                                    // и тормознуть его без отдельного потока не получается
        VT.emplace_back(sum, std::ref(V1), std::ref(V2), std::ref(V3), begin, end);
        begin = end;
    }

    for (auto& t : VT) {
        t.join();
    }
}

double Timer(int numThreads) {
    double clock;
    auto start = std::chrono::high_resolution_clock::now();
    vecThread(numThreads);
    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> time = end - start;
    clock = time.count();
  
    return clock;
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    const int threadCounts[] = { 1, 2, 4, 8, 16 };
    const int sizes[] = { 1000, 10000, 100000, 1000000 };

    V1.resize(1000000);
    V2.resize(1000000);
    V3.resize(1000000);
    for (int i = 0; i < 1000000; i++) {
        V1[i] = i % 100;
        V2[i] = i % 77;
    }

    int count = sizeof(sizes) / sizeof(sizes[0]);
      
    thread t1(started, sizes, count);
    t1.join();
    for (int t : threadCounts) {
        std::cout << (std::to_string(t) + " потоков    ");
        V1.resize(t); V2.resize(t); V3.resize(t);

        std::cout  << std::fixed << std::setprecision(6);

       for (int v : sizes) {
            double ms = Timer(v);
            std::cout << "\t" << ms;
        }
        std::cout << "\n";
    }
    return 0;
}
