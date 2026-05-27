#include <iostream>
#include <vector>
#include <cmath>
#include <random>
#include <chrono>

bool static heavyCompare(int a, int b) {
    volatile double dummy = 0.0;
    for (int i = 1; i <= 5; ++i) {
        dummy += std::sin(a * i) + std::cos(b * i);
    }

    return a < b;
}

int static partition(std::vector<int>& arr, int low, int high) {
    int pivot = arr[high];
    int i = (low - 1);

    for (int j = low; j <= high - 1; j++) {
        if (heavyCompare(arr[j], pivot)) {
            i++;
            std::swap(arr[i], arr[j]);
        }
    }
    std::swap(arr[i + 1], arr[high]);
    return (i + 1);
}

void static customQuickSort(std::vector<int>& arr, int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        customQuickSort(arr, low, pi - 1);
        customQuickSort(arr, pi + 1, high);
    }
}

int main() {
    const int N = 100'000'000;
    std::vector<int> data(N);

    std::mt19937 gen(42);
    std::uniform_int_distribution<> dis(1, N);

    for (int i = 0; i < N; ++i) {
        data[i] = dis(gen);
    }

    std::cout << "Sorting " << N << " elements...\n";

    auto start_time = std::chrono::high_resolution_clock::now();

    customQuickSort(data, 0, N - 1);

    auto end_time = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> elapsed = end_time - start_time;

    std::cout << "Sequential execution time: " << elapsed.count() << " seconds\n";

    return 0;
}