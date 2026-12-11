#ifndef LAB8_GRAPH_HPP
#define LAB8_GRAPH_HPP

#include <iomanip>
#include <iostream>
#include <random>
#include <sstream>
#include <string>
#include <vector>

using Matrix = std::vector<std::vector<int>>;

template <class Number>
bool read_number(const char* prompt, Number& value)
{
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line)) {
        return false;
    }

    std::istringstream input(line);
    char extra;
    return (input >> value) && !(input >> extra);
}

inline Matrix generate_graph(int n, double probability, std::mt19937& rng)
{
    Matrix matrix(n, std::vector<int>(n, 0));
    std::bernoulli_distribution has_edge(probability / 100.0);

    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            int edge = has_edge(rng);
            matrix[i][j] = edge;
            matrix[j][i] = edge;
        }
    }

    return matrix;
}

inline void print_matrix(const Matrix& matrix)
{
    int n = static_cast<int>(matrix.size());

    std::cout << "\nAdjacency matrix:\n    ";
    for (int i = 0; i < n; ++i) {
        std::cout << std::setw(4) << i + 1;
    }
    std::cout << '\n';

    for (int i = 0; i < n; ++i) {
        std::cout << std::setw(4) << i + 1;
        for (int edge : matrix[i]) {
            std::cout << std::setw(4) << edge;
        }
        std::cout << '\n';
    }
}

inline void print_order(const char* title, const std::vector<int>& order)
{
    std::cout << title;
    for (int vertex : order) {
        std::cout << ' ' << vertex + 1;
    }
    std::cout << '\n';
}

template <class Queue>
std::vector<int> bfs_matrix(const Matrix& matrix, int start)
{
    int n = static_cast<int>(matrix.size());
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

            for (int neighbor = 0; neighbor < n; ++neighbor) {
                if (matrix[vertex][neighbor] == 1 && !visited[neighbor]) {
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

#endif