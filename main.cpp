// Problem 3. Create an array of 10 characters and two threads having access to functionX and functionY. 
// functionX() produces 100 characters and functionY() consumes the characters from the array such that 
// functionX() never overwrites its characters and functionY() never consumes when the array is empty.

#include<iostream>
#include<thread>
#include<chrono>
#include<mutex>
#include<condition_variable>
#include <deque>

using namespace std;

mutex mtx;
condition_variable cv_producer, cv_consumer;


char Chararray[10];    // Shared array of characters
int head = 0;      // Next insertion point
int tail = 0;      // Next removal point
int bufferCount = 0;     // Occupied slots (0 to 10)

void functionX() {
    for (int i = 0; i < 100; ++i) {
        unique_lock<mutex> lock(mtx);

        cv_producer.wait(lock, [] { return bufferCount < 10; });

        char c = 'A' + (i % 26);

        Chararray[head] = c;
        head = (head + 1) % 10;
        bufferCount++;

        cv_consumer.notify_one();

        cout << "Produced: " << c << endl;
        lock.unlock(); // never sleep while holding the lock
        this_thread::sleep_for(chrono::milliseconds(100));

    }
}

void functionY() {
    for (int i = 0; i < 100; ++i) {
        unique_lock<mutex> lock(mtx);

        cv_consumer.wait(lock, [] { return bufferCount > 0; });

        char c = Chararray[tail];
        tail = (tail + 1) % 10;
        bufferCount--;

        cv_producer.notify_one();

        cout << "Consumed: " << c << endl;
    }
}

int main() {
    thread producer(functionX);
    thread consumer(functionY);

    producer.join();
    consumer.join();

    cout << "All characters produced and consumed!" << endl;
    return 0;
}