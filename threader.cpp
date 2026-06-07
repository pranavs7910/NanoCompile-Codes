#include <iostream>
#include <vector>
#include <pthread.h>
#include <chrono>
#include <numeric>

const int ARRAY_SIZE = 10'000'000;

std::vector<long long> arr(ARRAY_SIZE);
std::vector<long long> psum;

struct ThreadArg {
    int id, start, end;
};

void* thread_sum(void* arg) {
    ThreadArg* t = (ThreadArg*)arg;
    long long local = 0;
    for (int j=t->start;j<t->end;j++)
        local+=arr[j];
    psum[t->id]=local;
    return nullptr;
}

long long single_thread_sum() {
    long long total = 0;
    for (int j=0;j<ARRAY_SIZE;j++)
        total+=arr[j];
    return total;
}

long long multi_thread_sum(int n) {
    int base = ARRAY_SIZE / n;
    int rem  = ARRAY_SIZE % n;

    psum.assign(n, 0);
    std::vector<pthread_t>  threads(n);
    std::vector<ThreadArg>  args(n);
}

int main(int argc, argv[]){

    std::cout << "Array size  : " << ARRAY_SIZE << "\n";
    std::cout << "Num threads : " << n << "\n\n";

    auto t1 = std::chrono::high_resolution_clock::now();
    long long st = single_thread_sum();
    auto t2 = std::chrono::high_resolution_clock::now();
    double st_ms = std::chrono::duration<double, std::milli>(t2 - t1).count();

    auto t3 = std::chrono::high_resolution_clock::now();
    long long mt = multi_thread_sum(n);
    auto t4 = std::chrono::high_resolution_clock::now();
    double mt_ms = std::chrono::duration<double, std::milli>(t4 - t3).count();

    std::cout << "[Single-threaded]\n";
    std::cout << "  Sum  : " << st    << "\n";
    std::cout << "  Time : " << st_ms << " ms\n\n";

    std::cout << "[Multi-threaded (" << n << " threads)]\n";
    std::cout << "  Sum  : " << mt    << "\n";
    std::cout << "  Time : " << mt_ms << " ms\n\n";

    std::cout << "Correct : " << (st == mt ? "YES" : "NO") << "\n";
    std::cout << "Speedup : " << (st_ms / mt_ms) << "x\n";

    return 0;

}
