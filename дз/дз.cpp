#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <boost/thread.hpp> 
#include <mutex>            
#include <condition_variable>
#include <atomic>           
#include <chrono>           

using namespace std;

atomic<int> processed_files(0); 
mutex mtx;                      
condition_variable cv;          
int finished_threads = 0;       
int total_files = 0;            
void process_file(string filename) {
    ifstream in(filename);
    if (!in.is_open()) {
        cout << "Не могу открыть файл: " << filename << endl;

                lock_guard<mutex> lock(mtx);
        finished_threads++;
        cv.notify_one();
        return;
    }

    int words = 0;
    int chars = 0;
    string word;

        while (in >> word) {
        words++;
        chars += word.length();
    }
    in.close();

        string out_name = "processed_" + filename;
    ofstream out(out_name);
    out << "Слов: " << words << endl;
    out << "Символов (без пробелов): " << chars << endl;
    out.close();

        processed_files++;

        lock_guard<mutex> lock(mtx);
    finished_threads++;
    cv.notify_one(); }

int main() {
    setlocale(LC_ALL, "Russian");
    ofstream f1("data1.txt"); f1 << "Первый тестовый файл. Проверка работы потока 1."; f1.close();
    ofstream f2("data2.txt"); f2 << "Второй файл. Тут слов немного больше, чем в первом."; f2.close();
    ofstream f3("data3.txt"); f3 << "Третий файл. Завершаем проверку многопоточности."; f3.close();

        vector<string> files = { "data1.txt", "data2.txt", "data3.txt" };
    total_files = files.size();

        auto start_time = chrono::high_resolution_clock::now();

        vector<boost::thread*> threads;

        for (int i = 0; i < total_files; i++) {
        threads.push_back(new boost::thread(process_file, files[i]));
    }

        unique_lock<mutex> lock(mtx);
    cv.wait(lock, [] { return finished_threads == total_files; });

        for (int i = 0; i < total_files; i++) {
        threads[i]->join();
        delete threads[i];
    }

        auto end_time = chrono::high_resolution_clock::now();
    chrono::duration<double> diff = end_time - start_time;

        cout << "--- Итоги работы ---" << endl;
    cout << "Обработано файлов: " << processed_files.load() << endl;
    cout << "Потрачено времени: " << diff.count() << " секунд." << endl;

    return 0;
}
