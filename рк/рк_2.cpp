#include <iostream>
#include <thread>
#include <semaphore>
#include <atomic>
#include <mutex>
#include <chrono>
#include <ctime>

using namespace std;

counting_semaphore<3> m_sem(3);
counting_semaphore<10> z_sem(10);

atomic<int> done(0);
mutex p_mtx;

void work(int id) {
    while (true) {
        if (!z_sem.try_acquire()) {
            break;
        }

        m_sem.acquire();

        int t = rand() % 2 + 1;

        p_mtx.lock();
        cout << "Рабочий " << id << " загрузил заготовку в машину. Время: " << t << " сек\n";
        p_mtx.unlock();

        this_thread::sleep_for(chrono::seconds(t));

        done++;

        p_mtx.lock();
        cout << "Рабочий " << id << " закончил. Обработано заготовок: " << done << "\n";
        p_mtx.unlock();

        m_sem.release();
    }

    p_mtx.lock();
    cout << "Рабочий " << id << " завершил работу (заготовки закончились)\n";
    p_mtx.unlock();
}

int main() {
    setlocale(LC_ALL, "Russian");
    srand(time(NULL));

    const int w_count = 5;
    thread w[w_count];

    for (int i = 0; i < w_count; i++) {
        w[i] = thread(work, i + 1);
    }

    for (int i = 0; i < w_count; i++) {
        w[i].join();
    }

    cout << "\nВсе заготовки обработаны. Всего: " << done << endl;

    return 0;
}