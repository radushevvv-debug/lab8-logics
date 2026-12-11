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

using AdjacencyLists = std::vector<std::vector<int>>;

AdjacencyLists build_lists(const Matrix& matrix)
{
    int n = static_cast<int>(matrix.size());
    AdjacencyLists lists(n);

    for (int vertex = 0; vertex < n; ++vertex) {
        for (int neighbor = 0; neighbor < n; ++neighbor) {
            if (matrix[vertex][neighbor] == 1) {
                lists[vertex].push_back(neighbor);
            }
        }
    }

    return lists;
}

template <class Queue>
std::vector<int> bfs_lists(const AdjacencyLists& lists, int start)
{
    int n = static_cast<int>(lists.size());
    std::vector<char> visited(n, 0);
    std::vector<int> order;
    order.reserve(n);
    Queue queue;

    auto visit_component = [&](int root) {
        queue.push(root);
        visited[root] = 1;

        while (!queue.empty()) {
            int vertex = queue.front();
            queue.pop();
            order.push_back(vertex);

            for (int neighbor : lists[vertex]) {
                if (!visited[neighbor]) {
                    queue.push(neighbor);
                    visited[neighbor] = 1;
                }
            }
        }
    };

    visit_component(start);

    for (int vertex = 0; vertex < n; ++vertex) {
        if (!visited[vertex]) {
            visit_component(vertex);
        }
    }

    return order;
}

using Traversal = std::vector<int> (*)(const std::vector<std::vector<int>>&, int);

struct TimingRow {
    int vertices;
    double standard_ms;
    double linked_ms;
};

double measure_bfs(Traversal bfs, const std::vector<std::vector<int>>& graph,
                   const std::vector<int>& expected)
{
    auto begin = std::chrono::steady_clock::now();
    auto order = bfs(graph, 0);
    auto end = std::chrono::steady_clock::now();

    if (order != expected) {
        throw std::logic_error("The BFS orders differ.");
    }

    return std::chrono::duration<double, std::milli>(end - begin).count();
}

TimingRow compare_queues(const std::vector<std::vector<int>>& graph,
                         Traversal standard_bfs, Traversal linked_bfs,
                         const std::vector<int>& expected, int runs)
{
    if (standard_bfs(graph, 0) != expected || linked_bfs(graph, 0) != expected) {
        throw std::logic_error("The BFS orders differ.");
    }

    double standard_time = 0.0;
    double linked_time = 0.0;

    for (int run = 0; run < runs; ++run) {
        if (run % 2 == 0) {
            standard_time += measure_bfs(standard_bfs, graph, expected);
            linked_time += measure_bfs(linked_bfs, graph, expected);
        } else {
            linked_time += measure_bfs(linked_bfs, graph, expected);
            standard_time += measure_bfs(standard_bfs, graph, expected);
        }
    }

    return {static_cast<int>(graph.size()), standard_time / runs,
            linked_time / runs};
}

void print_table(const char* title, int probability, int runs,
                 const std::vector<TimingRow>& rows)
{
    std::cout << '\n' << title << ", edge probability " << probability << "%\n";
    std::cout << "Average BFS time over " << runs << " runs\n";
    std::cout << std::setw(8) << "Vertices"
              << std::setw(17) << "std::queue, ms"
              << std::setw(20) << "Linked queue, ms" << '\n';
    std::cout << std::fixed << std::setprecision(3);

    for (const TimingRow& row : rows) {
        std::cout << std::setw(8) << row.vertices
                  << std::setw(17) << row.standard_ms
                  << std::setw(20) << row.linked_ms << '\n';
    }
}

int main()
{
    try {
        constexpr int runs = 20;
        const int probabilities[] = {20, 80};
        const int sizes[] = {100, 300, 600, 1200};

        for (int probability : probabilities) {
            std::mt19937 rng{8};
            std::vector<TimingRow> matrix_times;
            std::vector<TimingRow> list_times;

            for (int n : sizes) {
                Matrix matrix = generate_graph(n, probability, rng);
                AdjacencyLists lists = build_lists(matrix);
                auto expected = bfs_matrix<std::queue<int>>(matrix, 0);

                matrix_times.push_back(compare_queues(
                    matrix, bfs_matrix<std::queue<int>>, bfs_matrix<LinkedQueue>,
                    expected, runs));

                list_times.push_back(compare_queues(
                    lists, bfs_lists<std::queue<int>>, bfs_lists<LinkedQueue>,
                    expected, runs));
            }

            print_table("Adjacency matrix", probability, runs, matrix_times);
            print_table("Adjacency lists", probability, runs, list_times);
        }

        std::cout << "\nBFS orders matched for both queues and representations.\n";
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }

    return 0;
}