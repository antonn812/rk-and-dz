#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <atomic>
#include <chrono>
#include <ctime>

using namespace std;

int st_count = 3;
int w_count = 5;

mutex mtx;
condition_variable cv;

bool st[3] = { false, false, false };

atomic<int> done(0);

int get_st() {
    for (int i = 0; i < st_count; i++) {
        if (!st[i]) return i;
    }
    return -1;
}

void work(int id) {
    int t = rand() % 3 + 1;

    unique_lock<mutex> lk(mtx);

    cv.wait(lk, [] { return get_st() != -1; });

    int s_id = get_st();
    st[s_id] = true;

    cout << "Рабочий " << id << " занял станок " << s_id + 1 << " на " << t << " сек\n";

    lk.unlock();

    this_thread::sleep_for(chrono::seconds(t));

    lk.lock();
    st[s_id] = false;
    done++;

    cout << "Рабочий " << id << " ушел со станка " << s_id + 1 << ". Готово: " << done << "\n";

    cv.notify_one();
}

int main() {
    setlocale(LC_ALL, "Russian");
    srand(time(NULL));

    thread w[5];

    for (int i = 0; i < w_count; i++) {
        w[i] = thread(work, i + 1);
    }

    for (int i = 0; i < w_count; i++) {
        w[i].join();
    }

    cout << "\nВсего сделано: " << done << endl;

    return 0;
}