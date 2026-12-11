#include "graph.hpp"

#include <exception>
#include <queue>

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

std::vector<int> bfs_lists(const AdjacencyLists& lists, int start)
{
    int n = static_cast<int>(lists.size());
    std::vector<char> visited(n, 0);
    std::vector<int> order;
    order.reserve(n);
    std::queue<int> queue;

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

int main()
{
    int n;
    double probability;

    if (!read_number("Enter the number of vertices: ", n) || n < 1) {
        std::cerr << "Enter a positive integer.\n";
        return 1;
    }

    if (!read_number("Enter edge probability (0-100%): ", probability) ||
        !(probability >= 0.0 && probability <= 100.0)) {
        std::cerr << "Enter a probability from 0 to 100.\n";
        return 1;
    }

    try {
        std::mt19937 rng{std::random_device{}()};
        Matrix matrix = generate_graph(n, probability, rng);
        print_matrix(matrix);

        int start;
        if (!read_number("Enter the starting vertex: ", start) ||
            start < 1 || start > n) {
            std::cerr << "Enter a vertex from 1 to " << n << ".\n";
            return 1;
        }
        --start;

        AdjacencyLists lists = build_lists(matrix);
        print_order("BFS (matrix):", bfs_matrix<std::queue<int>>(matrix, start));
        print_order("BFS (lists):", bfs_lists(lists, start));
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }

    return 0;
}