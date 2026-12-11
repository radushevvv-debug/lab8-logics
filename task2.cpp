#include "graph.hpp"

#include <chrono>
#include <exception>
#include <queue>
#include <stdexcept>

class LinkedQueue {
    struct Node {
        int vertex;
        Node* next;
    };

    Node* front_node = nullptr;
    Node* rear_node = nullptr;

public:
    LinkedQueue() = default;
    LinkedQueue(const LinkedQueue&) = delete;
    LinkedQueue& operator=(const LinkedQueue&) = delete;

    ~LinkedQueue()
    {
        while (!empty()) {
            pop();
        }
    }

    bool empty() const
    {
        return front_node == nullptr;
    }

    int front() const
    {
        return front_node->vertex;
    }

    void push(int vertex)
    {
        Node* node = new Node{vertex, nullptr};
        if (rear_node == nullptr) {
            front_node = node;
        } else {
            rear_node->next = node;
        }
        rear_node = node;
    }

    void pop()
    {
        Node* removed = front_node;
        front_node = front_node->next;
        delete removed;

        if (front_node == nullptr) {
            rear_node = nullptr;
        }
    }
};

template <class Queue>
double measure_bfs(const Matrix& matrix, const std::vector<int>& expected)
{
    auto begin = std::chrono::steady_clock::now();
    auto order = bfs_matrix<Queue>(matrix, 0);
    auto end = std::chrono::steady_clock::now();

    if (order != expected) {
        throw std::logic_error("The BFS orders differ.");
    }

    return std::chrono::duration<double, std::milli>(end - begin).count();
}

void compare_queues(const Matrix& matrix, int runs)
{
    auto expected = bfs_matrix<std::queue<int>>(matrix, 0);
    if (bfs_matrix<LinkedQueue>(matrix, 0) != expected) {
        throw std::logic_error("The BFS orders differ.");
    }

    double standard_time = 0.0;
    double linked_time = 0.0;

    for (int run = 0; run < runs; ++run) {
        if (run % 2 == 0) {
            standard_time += measure_bfs<std::queue<int>>(matrix, expected);
            linked_time += measure_bfs<LinkedQueue>(matrix, expected);
        } else {
            linked_time += measure_bfs<LinkedQueue>(matrix, expected);
            standard_time += measure_bfs<std::queue<int>>(matrix, expected);
        }
    }

    std::cout << std::setw(8) << matrix.size()
              << std::setw(17) << standard_time / runs
              << std::setw(20) << linked_time / runs << '\n';
}

int main()
{
    try {
        const Matrix example = {
            {0, 1, 1, 0, 0, 1},
            {1, 0, 0, 1, 0, 0},
            {1, 0, 0, 0, 1, 0},
            {0, 1, 0, 0, 0, 0},
            {0, 0, 1, 0, 0, 0},
            {1, 0, 0, 0, 0, 0}
        };

        print_matrix(example);
        print_order("BFS (std::queue):", bfs_matrix<std::queue<int>>(example, 0));
        print_order("BFS (linked queue):", bfs_matrix<LinkedQueue>(example, 0));

        constexpr int runs = 20;
        constexpr double probability = 20.0;
        const int sizes[] = {100, 300, 600, 1200};
        std::mt19937 rng{8};

        std::cout << "\nAverage BFS time over " << runs
                  << " runs, edge probability " << probability << "%\n";
        std::cout << std::setw(8) << "Vertices"
                  << std::setw(17) << "std::queue, ms"
                  << std::setw(20) << "Linked queue, ms" << '\n';
        std::cout << std::fixed << std::setprecision(3);

        for (int n : sizes) {
            Matrix matrix = generate_graph(n, probability, rng);
            compare_queues(matrix, runs);
        }
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }

    return 0;
}