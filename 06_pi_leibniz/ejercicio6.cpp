#include <iostream>
#include <iomanip>
#include <pthread.h>

constexpr int NUM_THREADS = 4;
constexpr long long TERMS = 200000000LL;

struct Task {
    int id;
    long long start;
    long long end;
    double partial_sum;
};

void* leibniz_worker(void* arg) {
    Task* task = static_cast<Task*>(arg);
    double sum = 0.0;

    for (long long k = task->start; k < task->end; ++k) {
        double sign = (k % 2 == 0) ? 1.0 : -1.0;
        sum += sign / static_cast<double>(2 * k + 1);
    }

    task->partial_sum = sum;
    return nullptr;
}

int main() {
    pthread_t threads[NUM_THREADS];
    Task tasks[NUM_THREADS];
    long long chunk = TERMS / NUM_THREADS;

    for (int i = 0; i < NUM_THREADS; ++i) {
        tasks[i].id = i + 1;
        tasks[i].start = i * chunk;
        tasks[i].end = (i == NUM_THREADS - 1) ? TERMS : (i + 1) * chunk;
        tasks[i].partial_sum = 0.0;
        pthread_create(&threads[i], nullptr, leibniz_worker, &tasks[i]);
    }

    double total = 0.0;
    for (int i = 0; i < NUM_THREADS; ++i) {
        pthread_join(threads[i], nullptr);
        std::cout << "Hilo " << tasks[i].id << " [" << tasks[i].start
                  << " .. " << tasks[i].end << ") -> suma parcial: "
                  << std::setprecision(10) << tasks[i].partial_sum << "\n";
        total += tasks[i].partial_sum;
    }

    double pi_approx = 4.0 * total;
    std::cout << std::setprecision(12)
              << "Aproximacion de pi (Leibniz, " << TERMS << " terminos): "
              << pi_approx << "\n";
    return 0;
}
