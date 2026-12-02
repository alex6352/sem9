#include <array>
#include <exception>
#include <iostream>
#include <stdexcept>
#include <string_view>

namespace {

constexpr int capacity = 6;

class Stack {
    std::array<int, capacity> data{};
    int size = 0;

   public:
    void push(int value) {
        if (size == capacity) {
            throw std::overflow_error("Stack is full");
        }
        data[size++] = value;
    }

    int pop() {
        if (size == 0) {
            throw std::underflow_error("Stack is empty");
        }
        return data[--size];
    }

    void print() const {
        std::cout << "top=" << size << " [";
        for (int i = 0; i < capacity; ++i) {
            if (i > 0)
                std::cout << ' ';
            if (i < size)
                std::cout << data[i];
            else
                std::cout << '-';
        }
        std::cout << "]\n";
    }
};

class TwoStacks {
    std::array<int, capacity> data{};
    int left = 0;
    int right = capacity;

    void check_space() const {
        if (left == right) {
            throw std::overflow_error("Shared array is full");
        }
    }

   public:
    void push_left(int value) {
        check_space();
        data[left++] = value;
    }

    void push_right(int value) {
        check_space();
        data[--right] = value;
    }

    int pop_left() {
        if (left == 0)
            throw std::underflow_error("Left stack is empty");
        return data[--left];
    }

    int pop_right() {
        if (right == capacity)
            throw std::underflow_error("Right stack is empty");
        return data[right++];
    }

    void print() const {
        std::cout << "indexes:  0 1 2 3 4 5\narray:   [ ";
        for (int i = 0; i < capacity; ++i) {
            if (i < left || i >= right)
                std::cout << data[i] << ' ';
            else
                std::cout << "- ";
        }
        std::cout << "] left=" << left << " right=" << right
                  << '\n';
    }
};

class Queue {
    std::array<int, capacity> data{};
    int head = 0;
    int tail = 0;

    static int next(int index) {
        return (index + 1) % capacity;
    }

   public:
    void enqueue(int value) {
        const int next_tail = next(tail);
        if (next_tail == head)
            throw std::overflow_error("Queue is full");
        data[tail] = value;
        tail = next_tail;
    }

    int dequeue() {
        if (head == tail)
            throw std::underflow_error("Queue is empty");
        const int value = data[head];
        head = next(head);
        return value;
    }

    void print() const {
        // Display positions numbered from 1, as in the
        // assignment.
        std::cout << "head=" << head + 1 << " tail=" << tail + 1
                  << " [";
        const int count = (tail - head + capacity) % capacity;
        for (int i = 0; i < capacity; ++i) {
            if (i > 0)
                std::cout << ' ';
            const int offset = (i - head + capacity) % capacity;
            if (offset < count)
                std::cout << data[i];
            else
                std::cout << '-';
        }
        std::cout << "]\n";
    }
};

class Deque {
    std::array<int, capacity> data{};
    int head = 0;
    int size = 0;

    int position(int offset) const {
        return (head + offset) % capacity;
    }

    void check_space() const {
        if (size == capacity)
            throw std::overflow_error("Deque is full");
    }

    void check_nonempty() const {
        if (size == 0)
            throw std::underflow_error("Deque is empty");
    }

   public:
    void push_front(int value) {
        check_space();
        head = position(capacity - 1);
        data[head] = value;
        ++size;
    }

    void push_back(int value) {
        check_space();
        data[position(size)] = value;
        ++size;
    }

    int pop_front() {
        check_nonempty();
        const int value = data[head];
        head = position(1);
        --size;
        return value;
    }

    int pop_back() {
        check_nonempty();
        --size;
        return data[position(size)];
    }

    void print() const {
        std::cout << "indexes:  0 1 2 3 4 5\narray:   [ ";
        for (int i = 0; i < capacity; ++i) {
            const int offset = (i - head + capacity) % capacity;
            if (offset < size)
                std::cout << data[i] << ' ';
            else
                std::cout << "- ";
        }
        std::cout << "] head=" << head << " size=" << size
                  << "\nfront [ ";
        for (int offset = 0; offset < size; ++offset)
            std::cout << data[position(offset)] << ' ';
        std::cout << "] back\n";
    }
};

void task1() {
    Stack stack;
    stack.print();
    for (int value : {4, 1, 3}) {
        stack.push(value);
        std::cout << "push " << value << ": ";
        stack.print();
    }
    std::cout << "pop -> " << stack.pop() << ": ";
    stack.print();
    stack.push(8);
    std::cout << "push 8: ";
    stack.print();
    std::cout << "pop -> " << stack.pop() << ": ";
    stack.print();
}

void task2() {
    TwoStacks stacks;
    stacks.print();
    for (int value : {4, 1, 2, 3}) {
        stacks.push_left(value);
        std::cout << "push_left(" << value << ")\n";
        stacks.print();
    }
    for (int value : {9, 7}) {
        stacks.push_right(value);
        std::cout << "push_right(" << value << ")\n";
        stacks.print();
    }
    std::cout << "pop left -> " << stacks.pop_left() << '\n';
    stacks.print();
    stacks.push_right(8);
    std::cout << "push_right(8)\n";
    stacks.print();
    std::cout << "pop right -> " << stacks.pop_right() << '\n';
    stacks.print();
    std::cout << "pop right -> " << stacks.pop_right() << '\n';
    stacks.print();
}

void task3() {
    Queue queue;
    queue.print();
    for (int value : {4, 1, 3}) {
        queue.enqueue(value);
        std::cout << "enqueue " << value << ": ";
        queue.print();
    }
    std::cout << "dequeue -> " << queue.dequeue() << ": ";
    queue.print();
    queue.enqueue(8);
    std::cout << "enqueue 8: ";
    queue.print();
    std::cout << "dequeue -> " << queue.dequeue() << ": ";
    queue.print();
}

void task4() {
    Queue queue;
    queue.print();
    std::cout << "dequeue from empty queue\n";
    try {
        queue.dequeue();
    } catch (const std::underflow_error& error) {
        std::cout << error.what() << '\n';
        queue.print();
    }
    for (int value = 1; value < capacity; ++value) {
        queue.enqueue(value);
        std::cout << "enqueue(" << value << ")\n";
        queue.print();
    }
    std::cout << "enqueue into full queue\n";
    try {
        queue.enqueue(capacity);
    } catch (const std::overflow_error& error) {
        std::cout << error.what() << '\n';
        queue.print();
    }
    std::cout << "dequeue -> " << queue.dequeue() << '\n';
    queue.print();
    queue.enqueue(capacity);
    std::cout << "enqueue(" << capacity << ")\n";
    queue.print();
}

void task5() {
    Deque deque;
    deque.print();
    deque.push_back(4);
    std::cout << "push_back(4)\n";
    deque.print();
    deque.push_front(9);
    std::cout << "push_front(9)\n";
    deque.print();
    deque.push_back(8);
    std::cout << "push_back(8)\n";
    deque.print();
    std::cout << "pop back -> " << deque.pop_back() << '\n';
    deque.print();
    std::cout << "pop front -> " << deque.pop_front() << '\n';
    deque.print();
    std::cout << "pop front -> " << deque.pop_front() << '\n';
    deque.print();
}

}  // namespace

int main(int argc, char* argv[]) {
    constexpr std::array tasks{task1, task2, task3, task4,
                               task5};
    const std::string_view choice = argc == 2 ? argv[1] : "";
    if (choice.size() != 1 || choice[0] < '1' ||
        choice[0] > '5') {
        std::cerr << "Usage: ./sem9 <1-5>\n";
        return 1;
    }
    try {
        tasks[choice[0] - '1']();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
    return 0;
}
